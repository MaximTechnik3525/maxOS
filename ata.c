unsigned char inb(unsigned short port);
void outb(unsigned short port, unsigned char data);
void sleep(unsigned int ms);
#define ATA_REG_DATA    0x1F0
#define ATA_REG_FEATURES    0x1F1
#define ATA_REG_SECCOUNT 0x1F2
#define ATA_REG_LBA_LO  0x1F3
#define ATA_REG_LBA_MID 0x1F4
#define ATA_REG_LBA_HI  0x1F5
#define ATA_REG_DRIVE   0x1F6
#define ATA_REG_COMMAND 0x1F7
#define ATA_REG_STATUS  0x1F7
#define ATA_CMD_READ_PIO    0x20
#define ATA_CMD_WRITE_PIO   0X30
#define ATA_CMD_CACHE_FLUSH 0xE7
#define ATA_SR_BSY  0x80
#define ATA_SR_DRQ  0x08
#define ATA_SR_DF   0x20
#define ATA_SR_ERR  0x01
unsigned int pci_read_config(unsigned char bus, unsigned char slot, unsigned char func, unsigned char offset);
void pci_write_config(unsigned char bus, unsigned char slot, unsigned char func, unsigned char offset, unsigned int value);
void map_mmio_region(unsigned int phys_addr);
#define HBA_PORT_IPM_ACTIVE 1
#define HBA_PORT_DET_PRESENT 3
#define FIS_TYPE_REG_H2D 0x27
#define ATA_CMD_READ_DMA_EX 0x25
#define ATA_CMD_WRITE_DMA_EX 0x35
typedef volatile struct {
    unsigned int clb, clbu, fb, fbu, is, ie, cmd, rsv0, tfd, sig, ssts, sctl, serr, sact, ci, sntf, fbs;
    unsigned int rsv1[11], vendor[4];
} HBA_PORT;
typedef volatile struct {
    unsigned int cap, ghc, is, pi, vs, ccc_ctl, ccc_pts, em_loc, em_ctl, cap2, bohc;
    unsigned char rsv[0xA0 - 0x2C], vendor[0x100 - 0xA0];
    HBA_PORT ports[32];
} HBA_MEM;
typedef struct {
    unsigned char cfl:5, a:1, w:1, p:1, r:1, b:1, c:1, rsv0:1, pmp:4;
    unsigned short prdtl;
    volatile unsigned int prdbc;
    unsigned int ctba, ctbau, rsv1[4];
} HBA_CMD_HEADER;
typedef struct {
    unsigned int dba, dbau, rsv0;
    unsigned int dbc:22, rsv1:9, i:1;
} HBA_PRDT_ENTRY;
typedef struct {
    unsigned char cfis[64], acmd[16], rsv[48];
    HBA_PRDT_ENTRY prdt_entry[1];
} HBA_CMD_TBL;
typedef struct {
    unsigned char fis_type, pmport:4, rsv0:3, c:1, command, featurel;
    unsigned char lba0, lba1, lba2, device, lba3, lba4, lba5, featureh;
    unsigned char countl, counth, icc, control, rsv1[4];
} FIS_REG_H2D;
static HBA_MEM* abar = 0;
static HBA_PORT* active_port = 0;
int disk_mode = 0;
static unsigned char ahci_clb[1024] __attribute__((aligned(1024)));
static unsigned char ahci_fb[256] __attribute__((aligned(256)));
static unsigned char ahci_ctba[256] __attribute__((aligned(128)));
static unsigned short ahci_dma_buf[256] __attribute__((aligned(16)));

static void ata_wait_bsy() {
    while (inb(ATA_REG_STATUS) & ATA_SR_BSY);
}
static void ata_wait_drq() {
    while (!(inb(ATA_REG_STATUS) & ATA_SR_DRQ));
}

static void ahci_stop_cmd(HBA_PORT* port) {
    port->cmd &= ~0x0001;
    port->cmd &= ~0x0010;
    int timeout = 100000;
    while (((port->cmd & 0x4000) || (port->cmd & 0x8000)) && timeout--);
}
static void ahci_start_cmd(HBA_PORT* port) {
    int timeout = 100000;
    while ((port->cmd & 0x8000) && timeout--);
    port->cmd |= 0x0010;
    port->cmd |= 0x0001;
}
int init_storage() {
    for (int bus = 0; bus < 8; bus++) {
        for (int slot = 0; slot < 32; slot++) {
            for (int func = 0; func < 8; func++) {
                unsigned int id = pci_read_config(bus, slot, func, 0x00);
                if ((id & 0xFFFF) == 0xFFFF) {
                    continue;
                }
                unsigned int class_rev = pci_read_config(bus, slot, func, 0x08);
                unsigned char base_class = (class_rev >> 24) & 0xFF;
                unsigned char sub_class = (class_rev >> 16) & 0xFF;
                if (base_class == 0x01 && sub_class == 0x06) {
                    unsigned int cmd = pci_read_config(bus, slot, func, 0x04);
                    pci_write_config(bus, slot, func, 0x04, cmd | 0x06);
                    unsigned int bar5 = pci_read_config(bus, slot, func, 0x24) & 0xFFFFFFF0;
                    if (bar5 != 0) {
                        map_mmio_region(bar5);
                        abar = (HBA_MEM*)bar5;
                        abar->ghc |= (1 << 31);
                        unsigned int pi = abar->pi;
                        for (int i = 0; i < 32; i++) {
                            if (pi & (1 << i)) {
                                HBA_PORT* port = &abar->ports[i];
                                unsigned int ssts = port->ssts;
                                unsigned char ipm = (ssts >> 8) & 0x0F;
                                unsigned char det = ssts & 0x0F;
                                if (det == HBA_PORT_DET_PRESENT && ipm == HBA_PORT_IPM_ACTIVE && port->sig == 0x00000101) {
                                    ahci_stop_cmd(port);
                                    for (int k = 0; k < 1024; k++) {
                                        ahci_clb[k] = 0;
                                    }
                                    for (int k = 0; k < 256; k++) {
                                        ahci_fb[k] = 0;
                                    }
                                    port->clb = (unsigned int)ahci_clb;
                                    port->clbu = 0;
                                    port->fb = (unsigned int)ahci_fb;
                                    port->fbu = 0;
                                    port->serr = 0xFFFFFFFF;
                                    port->is = 0xFFFFFFFF;
                                    ahci_start_cmd(port);
                                    active_port = port;
                                    disk_mode = 2;
                                    return 2;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    unsigned char ide_status = inb(ATA_REG_STATUS);
    if (ide_status != 0xFF && ide_status != 0x00 && ide_status != 0x7F) {
        disk_mode = 1;
        return 1;
    }
    disk_mode = 0;
    return 0;
}
static int ahci_rw_sector(unsigned int lba, unsigned short* buffer, int is_write) {
    if (!active_port) {
        return 0;
    }
    active_port->is = 0xFFFFFFFF;
    HBA_CMD_HEADER* cmdheader = (HBA_CMD_HEADER*)ahci_clb;
    cmdheader->cfl = sizeof(FIS_REG_H2D) / sizeof(unsigned int);
    cmdheader->w = is_write ? 1 : 0;
    cmdheader->prdtl = 1;
    cmdheader->prdbc = 0;
    cmdheader->ctba = (unsigned int)ahci_ctba;
    cmdheader->ctbau = 0;
    for (int i = 0; i < 256; i++) {
        ahci_ctba[i] = 0;
    }
    if (is_write) {
        for (int i = 0; i < 256; i++) {
            ahci_dma_buf[i] = buffer[i];
        }
    }
    HBA_CMD_TBL* cmdtbl = (HBA_CMD_TBL*)ahci_ctba;
    cmdtbl->prdt_entry[0].dba = (unsigned int)ahci_dma_buf;
    cmdtbl->prdt_entry[0].dbau = 0;
    cmdtbl->prdt_entry[0].dbc = 511;
    cmdtbl->prdt_entry[0].i = 1;
    FIS_REG_H2D* cmdfis = (FIS_REG_H2D*)(&cmdtbl->cfis);
    cmdfis->fis_type = FIS_TYPE_REG_H2D;
    cmdfis->c = 1;
    cmdfis->command = is_write ? ATA_CMD_WRITE_DMA_EX : ATA_CMD_READ_DMA_EX;
    cmdfis->lba0 = (unsigned char)lba;
    cmdfis->lba1 = (unsigned char)(lba >> 8);
    cmdfis->lba2 = (unsigned char)(lba >> 16);
    cmdfis->device = 1 << 6;
    cmdfis->lba3 = (unsigned char)(lba >> 24);
    cmdfis->lba4 = 0;
    cmdfis->lba5 = 0;
    cmdfis->countl = 1;
    cmdfis->counth = 0;
    int timeout = 1000000;
    while ((active_port->tfd & (ATA_SR_BSY | ATA_SR_DRQ)) && timeout--);
    if (timeout <= 0) {
        return 0;
    }
    active_port->ci = 1;
    while(1) {
        if ((active_port->ci & 1) == 0) {
            break;
        }
        if (active_port->is & (1 << 30)) {
            return 0;
        }
    }
    if (!is_write) {
        for (int i = 0; i < 256; i++) {
            buffer[i] = ahci_dma_buf[i];
        }
    }
    return 1;
}

void ata_read_sector(unsigned int lba, unsigned short* buffer) {
    if (disk_mode == 2) {
        ahci_rw_sector(lba, buffer, 0);
        return;
    }
    ata_wait_bsy();
    outb(ATA_REG_DRIVE, 0xE0 | ((lba >> 24) & 0x0F));
    outb(ATA_REG_SECCOUNT, 1);
    outb(ATA_REG_LBA_LO, (unsigned char)lba);
    outb(ATA_REG_LBA_MID, (unsigned char)(lba >> 8));
    outb(ATA_REG_LBA_HI, (unsigned char)(lba >> 16));
    outb(ATA_REG_COMMAND, ATA_CMD_READ_PIO);
    ata_wait_bsy();
    ata_wait_drq();
    for (int i = 0; i < 256; i++) {
        unsigned short data;
        __asm__ __volatile__("inw %1, %0" : "=a"(data) : "Nd"(ATA_REG_DATA));
        buffer[i] = data;
    }
}
void ata_write_sector(unsigned int lba, unsigned short* buffer) {
    if (disk_mode == 2) {
        ahci_rw_sector(lba, buffer, 1);
        return;
    }
    ata_wait_bsy();
    outb(ATA_REG_DRIVE, 0xE0 | ((lba >> 24) & 0x0F));
    outb(ATA_REG_SECCOUNT, 1);
    outb(ATA_REG_LBA_LO, (unsigned char)lba);
    outb(ATA_REG_LBA_MID, (unsigned char)(lba >> 8));
    outb(ATA_REG_LBA_HI, (unsigned char)(lba >> 16));
    outb(ATA_REG_COMMAND, ATA_CMD_WRITE_PIO);
    ata_wait_bsy();
    ata_wait_drq();
    for (int i = 0; i < 256; i++) {
        unsigned short data = buffer[i];
        __asm__ __volatile__("outw %0, %1" : : "a"(data), "Nd"(ATA_REG_DATA));
    }
    outb(ATA_REG_COMMAND, ATA_CMD_CACHE_FLUSH);
    ata_wait_bsy();
}