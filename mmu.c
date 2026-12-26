extern unsigned short* real_framebuffer;
void error(char* err);
void int_hex(unsigned int num, char* str);
unsigned int page_directory[1024] __attribute__((aligned(4096)));
unsigned int first_page_tables[32][1024] __attribute__((aligned(4096)));
unsigned int fb_page_table[2][1024] __attribute__((aligned(4096)));
int mmu_enabled = 0;
void serial_putchar(char c);
void serial_print(char* str);
struct idt_entry {
    unsigned short base_lo;
    unsigned short sel;
    unsigned char always0;
    unsigned char flags;
    unsigned short base_hi;
} __attribute__((packed));
struct idt_ptr {
    unsigned short limit;
    unsigned int base;
} __attribute__((packed));
struct idt_entry idt[32];
struct idt_ptr idtp;
void isr_test() {
    error("CPU Exception #DE (INT 0x00): Division by zero!");
}
void init_idt() {
    unsigned short cs = 0;
    __asm__ __volatile__("movw %%cs, %0" : "=r"(cs));
    unsigned int addr = (unsigned int)isr_test;
    idt[0].base_lo = addr & 0xFFFF;
    idt[0].sel = cs;
    idt[0].always0 = 0;
    idt[0].flags = 0x8E;
    idt[0].base_hi = (addr >> 16) & 0xFFFF;
    idtp.limit = sizeof(idt) - 1;
    idtp.base = (unsigned int)&idt;
    __asm__ __volatile__("lidt %0" : : "m"(idtp));
}
void isr_page_fault() {
    unsigned int fault_addr = 0;
    __asm__ __volatile__("movl %%cr2, %0" : "=r"(fault_addr));
    char hex_addr[12];
    int_hex(fault_addr, hex_addr);
    char msg[64] = "CPU Exception #PF (INT 14): Page Fault at ";
    int p = 42;
    for (int i = 0; hex_addr[i] != '\0'; i++) {
        msg[p++] = hex_addr[i];
    }
    msg[p] = '\0';
    error(msg);
}
__asm__(
    ".global isr14_stub\n\t"
    "isr14_stub:\n\t"
    "addl $4, %esp\n\t"
    "call isr_page_fault\n\t"
    "iret\n\t"
);
extern void isr14_stub();
void init_mmu() {
    unsigned short cs = 0;
    __asm__ __volatile__("movw %%cs, %0" : "=r"(cs));
    for (int i = 0; i < 1024; i++) {
        page_directory[i] = 0x00000002;
    }
    for (int t = 0; t < 32; t++) {
        for (int p = 0; p < 1024; p++) {
            unsigned int phys_addr = (t * 0x400000) + (p * 0x1000);
            if (t == 0 && p == 0) {
                first_page_tables[t][p] = 0x00000002;
            }
            else {
                first_page_tables[t][p] = phys_addr | 3;
            }
        }
        page_directory[t] = ((unsigned int)first_page_tables[t]) | 3;
    }
    unsigned int fb_base = ((unsigned int)real_framebuffer) & 0xFFC00000;
    unsigned int fb_dir_idx = fb_base >> 22;
    for (int k = 0; k < 2; k++) {
        for (int p = 0; p < 1024; p++) {
            fb_page_table[k][p] = (fb_base + k * 0x400000 + p * 0x1000) | 3;
        }
        page_directory[fb_dir_idx + k] = ((unsigned int)fb_page_table[k]) | 3;
    }
    unsigned int pf_addr = (unsigned int)isr14_stub;
    idt[14].base_lo = pf_addr & 0xFFFF;
    idt[14].sel = cs;
    idt[14].always0 = 0;
    idt[14].flags = 0x8E;
    idt[14].base_hi = (pf_addr >> 16) & 0xFFFF;
    __asm__ __volatile__(
        "movl %0, %%cr3\n\t"
        "movl %%cr0, %%eax\n\t"
        "orl $0x80000000, %%eax\n\t"
        "movl %%eax, %%cr0"
        :
        : "r"(page_directory)
        : "eax", "memory"
    );
    mmu_enabled = 1;
    if (mmu_enabled == 1) {
        serial_print("\nMMU initialized and enabled!\n");
    }
    else {
        serial_print("\nMMU disabled!\n");
    }
}
unsigned int mmio_page_table[1024] __attribute__((aligned(4096)));
void map_mmio_region(unsigned int phys_addr) {
    unsigned int base = phys_addr & 0xFFC00000;
    unsigned int dir_idx = base >> 22;
    for (int p = 0; p < 1024; p++) {
        mmio_page_table[p] = (base + p * 0x1000) | 0x13;
    }
    page_directory[dir_idx] = ((unsigned int)mmio_page_table) | 0x13;
    __asm__ __volatile__("movl %%cr3, %%eax; movl %%eax, %%cr3" ::: "eax", "memory");
}