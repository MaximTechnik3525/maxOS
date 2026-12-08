#include "maxos_api.h"
#pragma pack(push, 1)
typedef struct {
    unsigned char e_ident[16];
    unsigned short e_type;
    unsigned short e_machine;
    unsigned int e_version;
    unsigned int e_entry;
    unsigned int e_phoff;
    unsigned int e_shoff;
    unsigned int e_flags;
    unsigned short e_ehsize;
    unsigned short e_phentsize;
    unsigned short e_phnum;
    unsigned short e_shentsize;
    unsigned short e_shnum;
    unsigned short e_shstrndx;
} Elf32_Ehdr;
typedef struct {
    unsigned int p_type;
    unsigned int p_offset;
    unsigned int p_vaddr;
    unsigned int p_paddr;
    unsigned int p_filesz;
    unsigned int p_memsz;
    unsigned int p_flags;
    unsigned int p_align;
} Elf32_Phdr;
struct multiboot_info {
    unsigned int flags;
    unsigned int mem_lower;
    unsigned int mem_upper;
    unsigned int boot_device;
    unsigned int cmdline;
    unsigned int mods_count;
    unsigned int mods_addr;
    unsigned int syms[4];
    unsigned int mmap_length;
    unsigned int mmap_addr;
    unsigned int drives_length;
    unsigned int drives_addr;
    unsigned int config_table;
    unsigned int boot_loader_name;
    unsigned int apm_table;
    unsigned int vbe_control_info;
    unsigned int vbe_mode_info;
    unsigned short vbe_mode;
    unsigned short vbe_interface_seg;
    unsigned short vbe_interface_off;
    unsigned short vbe_interface_len;
    unsigned long long framebuffer_addr; 
    unsigned int framebuffer_pitch;
    unsigned int framebuffer_width;
    unsigned int framebuffer_height;
    unsigned char framebuffer_bpp;
    unsigned char framebuffer_type;
    unsigned char framebuffer_color_info[6];
};
#pragma pack(pop)
struct multiboot_mod_list {
    unsigned int mod_start;
    unsigned int mod_end;
    unsigned int cmdline;
    unsigned int pad;
};
char* demo_elf_addr = 0;
char* doom_elf_addr = 0;
unsigned char* doom_wad_addr = 0;
unsigned int doom_wad_size = 0;
void print_string(char* str, int x, int y, unsigned short color);
void draw_char(char c, int start_x, int start_y, unsigned short color);
unsigned char inb(unsigned short port);
void int_str(int num, char* str);
void outb(unsigned short port, unsigned char data);
void outw(unsigned short port, unsigned short val);
void shutdown();
char scan_code_to_ascii(unsigned char scan_code);
unsigned short* _gfx_memory_backend;
unsigned int REAL_PITCH = 2560;
#define gfx_memory_safe(y, x) _gfx_memory_backend[(y) * REAL_PITCH + (x)]
#define gfx_memory _gfx_memory_backend
unsigned short back_buffer[921600];
void draw_cursor(int mouse_x, int mouse_y);
void get_cpu(char* buffer);
void draw_window();
void wait_mouse(unsigned char type);
void init_mouse();
void prev_cursor();
void play_sound(unsigned int nfreq);
void no_sound();
void pong();
void help();
void cpu_win();
void reboot();
void filew();
void open_explorer();
void control_panel();
void error(char* err);
void ata_read_sector(unsigned int lba, unsigned short* buffer);
void ata_write_sector(unsigned int lba, unsigned short* buffer);
void open_file(int sector);
unsigned char bcd_to_binary(unsigned char bcd);
unsigned char read_rtc_register(unsigned char reg);
unsigned short text_col = 0x0000;
unsigned int ram_mb = 0;
char* bootloader = "Unknown";
unsigned short apm_supp = 0;
void sleep(unsigned int ms);
int str_in(char* main_string, char* substring);
void write(char* msg, int sector);
void read(int sector, char* output);
void power();unsigned int inl(unsigned short port);
void outl(unsigned short port, unsigned int data);
void pci_scan(int txt_x, int txt_y);
void screensaver();
void update_screen();
void pass();
void login_screen();
void glitch_void();
unsigned short* real_framebuffer;
unsigned short cursor_back[12][12] = {0};
unsigned char mouse_arrow[12][12] = {
    {1,1,0,0,0,0,0,0,0,0,0,0},
    {1,2,1,0,0,0,0,0,0,0,0,0},
    {1,2,2,1,0,0,0,0,0,0,0,0},
    {1,2,2,2,1,0,0,0,0,0,0,0},
    {1,2,2,2,2,1,0,0,0,0,0,0},
    {1,3,3,3,3,3,1,0,0,0,0,0},
    {1,3,3,3,3,3,3,1,0,0,0,0},
    {1,3,3,3,3,1,1,1,1,0,0,0},
    {1,3,1,1,3,1,0,0,0,0,0,0},
    {1,1,0,0,1,3,1,0,0,0,0,0},
    {0,0,0,0,0,1,1,1,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0}
};
unsigned char help_icon[12][12] = {
    {0,0,0,4,4,4,4,4,4,0,0,0},
    {0,0,4,1,1,1,1,1,1,4,0,0},
    {0,4,1,1,2,2,2,2,1,1,4,0},
    {4,1,1,2,2,1,2,2,1,1,1,4},
    {4,1,1,1,1,1,2,2,1,1,1,4},
    {4,3,3,3,3,2,2,3,3,3,3,4},
    {4,3,3,3,3,3,3,3,3,3,3,4},
    {4,3,3,3,3,2,2,3,3,3,3,4},
    {0,4,3,3,3,2,2,3,3,3,4,0},
    {0,0,4,3,3,3,3,3,3,4,0,0},
    {0,0,0,4,4,4,4,4,4,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
};
unsigned char arch_icon[12][12] = {
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {0,1,3,3,3,3,3,3,3,3,1,0},
    {0,1,3,3,3,3,3,3,3,3,1,0},
    {0,1,3,3,3,3,3,3,3,3,1,0},
    {0,1,4,4,4,4,4,4,4,4,1,0},
    {0,1,4,4,4,4,4,4,4,4,1,0},
    {0,1,4,4,4,4,4,4,4,4,1,0},
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {0,0,0,0,0,2,2,0,0,0,0,0},
    {0,0,2,2,2,2,2,2,2,2,0,0},
};
unsigned char note_icon[12][12] = {
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {0,1,3,3,3,3,3,3,3,3,1,0},
    {0,1,2,2,2,2,2,2,2,2,1,0},
    {0,1,3,3,3,3,3,3,3,3,1,0},
    {0,1,2,2,2,2,2,2,2,2,1,0},
    {0,1,4,4,4,4,4,4,4,4,1,0},
    {0,1,2,2,2,2,2,2,2,2,1,0},
    {0,1,4,4,4,4,4,4,4,4,1,0},
    {0,1,2,2,2,2,2,2,2,2,1,0},
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
};
unsigned char exp_icon[12][12] = {
    {0,0,0,4,4,4,4,4,4,0,0,0},
    {0,0,4,1,1,1,1,1,1,4,0,0},
    {0,4,1,1,1,1,1,1,1,1,4,0},
    {4,1,1,1,1,2,2,1,1,1,1,4},
    {4,1,1,1,2,0,0,2,1,1,1,4},
    {4,3,3,2,0,0,0,0,2,3,3,4},
    {4,3,3,3,2,0,0,2,3,3,3,4},
    {4,3,3,3,2,2,2,3,3,3,3,4},
    {0,4,3,3,3,3,3,3,3,3,4,0},
    {0,0,4,3,3,3,3,3,3,4,0,0},
    {0,0,0,4,4,4,4,4,4,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
};
unsigned char pong_icon[12][12] = {
    {0,0,0,0,0,0,3,3,3,0,0,0},
    {0,0,0,0,0,3,4,2,2,3,0,0},
    {0,0,0,0,0,3,2,2,2,3,0,0},
    {0,0,0,0,0,0,3,3,3,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,3,3,3,3,3,3,3,3,3,3,0},
    {3,4,4,4,4,4,4,4,4,4,4,3},
    {3,1,1,1,1,1,1,1,1,1,1,3},
    {3,5,5,5,5,5,5,5,5,5,5,3},
    {0,3,3,3,3,3,3,3,3,3,3,0},
    {0,0,0,0,0,0,0,0,0,0,0,0}
};
unsigned char off_icon[12][12] = {
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,1,1,0,0,0,0,0},
    {0,0,0,2,0,1,1,0,2,0,0,0},
    {0,0,2,1,2,1,1,2,1,2,0,0},
    {0,2,1,2,0,1,1,0,2,1,2,0},
    {0,2,1,2,0,1,1,0,2,1,2,0},
    {2,3,2,0,0,3,3,0,0,2,3,2},
    {2,3,2,0,0,3,3,0,0,2,3,2},
    {0,2,3,2,0,0,0,0,2,3,2,0},
    {0,2,3,2,2,2,2,2,2,3,2,0},
    {0,0,2,3,3,3,3,3,3,2,0,0},
    {0,0,0,2,2,2,2,2,2,0,0,0},
};
unsigned char effect_icon[12][12] = {
    {0,0,0,2,2,2,2,2,2,0,0,0},
    {0,0,0,2,1,1,1,1,2,0,0,0},
    {0,0,0,2,1,1,1,1,2,0,0,0},
    {0,0,0,0,2,1,1,2,0,0,0,0},
    {0,0,0,0,2,1,1,2,0,0,0,0},
    {0,0,0,0,2,1,1,2,0,0,0,0},
    {0,0,0,0,2,3,3,2,0,0,0,0},
    {0,0,0,0,2,2,2,2,0,0,0,0},
    {0,0,0,0,2,2,2,2,0,0,0,0},
    {0,0,0,0,2,3,3,2,0,0,0,0},
    {0,0,0,0,2,3,3,2,0,0,0,0},
    {0,0,0,0,2,2,2,2,0,0,0,0},
};
unsigned char td_icon[12][12] = {
    {0,0,0,0,0,2,2,0,0,0,0,0},
    {0,0,0,0,2,4,4,2,0,0,0,0},
    {0,0,0,2,4,3,1,1,2,0,0,0},
    {0,0,2,4,3,3,1,1,5,2,0,0},
    {0,2,4,3,3,3,1,1,5,5,2,0},
    {2,4,3,3,3,3,1,1,5,5,5,2},
    {2,3,3,3,3,3,1,1,5,5,5,2},
    {0,2,3,3,3,1,1,5,5,5,2,0},
    {0,0,2,3,3,1,5,5,5,2,0,0},
    {0,0,0,2,3,1,5,5,2,0,0,0},
    {0,0,0,0,2,5,5,2,0,0,0,0},
    {0,0,0,0,0,2,2,0,0,0,0,0}
};
unsigned char net_icon[12][12] = {
    {0,0,0,3,3,3,3,3,3,0,0,0},
    {0,3,3,4,4,4,4,4,4,3,3,0},
    {3,4,4,2,2,2,2,2,2,4,4,3},
    {3,2,3,3,3,3,3,3,3,3,2,3},
    {0,3,0,3,4,4,4,4,3,0,3,0},
    {0,0,3,4,1,1,1,1,4,3,0,0},
    {0,0,3,1,3,3,3,3,1,3,0,0},
    {0,0,0,3,0,4,4,0,3,0,0,0},
    {0,0,0,0,3,4,4,3,0,0,0,0},
    {0,0,0,3,5,1,1,5,3,0,0,0},
    {0,0,3,5,5,5,5,5,5,3,0,0},
    {0,0,3,3,3,3,3,3,3,3,0,0}
};
unsigned char synth_icon[12][12] = {
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {0,1,4,4,4,4,4,4,4,4,1,0},
    {0,1,2,2,3,2,3,2,2,3,1,0},
    {0,1,2,2,3,2,3,2,2,3,1,0},
    {0,1,2,2,3,2,3,2,2,3,1,0},
    {0,1,2,2,2,2,2,2,2,2,1,0},
    {0,1,2,1,2,1,2,1,2,1,1,0},
    {0,1,2,1,2,1,2,1,2,1,1,0},
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0}
};
unsigned char sad_smile_icon[24][24] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,2,2,2,0,0,0,0,0,0,2,2,2,0,0,0,0,0,0,0},
    {0,0,0,0,2,1,1,1,2,0,0,0,0,2,1,1,1,2,0,0,0,0,0,0},
    {0,0,0,0,2,1,1,1,2,0,0,0,0,2,1,1,1,2,0,0,0,0,0,0},
    {0,0,0,0,2,3,3,3,2,0,0,0,0,2,3,3,3,2,0,0,0,0,0,0},
    {0,0,0,0,0,2,2,2,0,0,0,0,0,0,2,2,2,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,0},
    {0,0,0,0,2,1,1,1,1,1,1,1,1,1,1,1,1,2,0,0,0,0,0,0},
    {0,0,0,2,1,3,1,3,1,3,1,3,1,3,1,3,1,3,2,0,0,0,0,0},
    {0,0,2,3,3,3,2,2,2,2,2,2,2,2,2,2,3,3,3,2,0,0,0,0},
    {0,0,2,3,3,2,0,0,0,0,0,0,0,0,0,0,2,3,3,2,0,0,0,0},
    {0,0,2,3,3,2,0,0,0,0,0,0,0,0,0,0,2,3,3,2,0,0,0,0},
    {0,0,0,2,2,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
};
//unsigned char empty_list[12][12] = {
//     {0,0,0,0,0,0,0,0,0,0,0,0},
//     {0,0,0,0,0,0,0,0,0,0,0,0},
//     {0,0,0,0,0,0,0,0,0,0,0,0},
//     {0,0,0,0,0,0,0,0,0,0,0,0},
//     {0,0,0,0,0,0,0,0,0,0,0,0},
//     {0,0,0,0,0,0,0,0,0,0,0,0},
//     {0,0,0,0,0,0,0,0,0,0,0,0},
//     {0,0,0,0,0,0,0,0,0,0,0,0},
//     {0,0,0,0,0,0,0,0,0,0,0,0},
//     {0,0,0,0,0,0,0,0,0,0,0,0},
//     {0,0,0,0,0,0,0,0,0,0,0,0},
//     {0,0,0,0,0,0,0,0,0,0,0,0},
// };
unsigned char panel_icon[12][12] = {
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {0,1,2,2,2,2,2,2,2,2,1,0},
    {0,1,2,1,1,2,1,2,1,2,1,0},
    {0,1,2,1,1,2,2,2,2,2,1,0},
    {0,1,3,3,3,3,3,3,3,3,1,0},
    {0,1,3,1,1,1,1,1,1,3,1,0},
    {0,1,3,3,3,3,3,3,3,3,1,0},
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
};
unsigned char pass_icon[12][12] = {
    {0,0,0,0,0,0,0,0,3,3,0,0},
    {0,0,0,0,0,0,0,3,2,2,3,0},
    {0,0,0,0,0,0,3,2,2,4,3,0},
    {0,0,3,3,3,3,2,2,3,4,3,0},
    {0,3,2,2,2,2,2,3,0,3,0,0},
    {3,4,3,3,3,3,4,3,0,0,0,0},
    {3,4,3,0,0,3,4,3,0,0,0,0},
    {3,4,3,0,0,3,4,3,0,0,0,0},
    {3,4,3,3,3,3,4,3,0,0,0,0},
    {3,0,4,4,4,4,3,0,0,0,0,0},
    {0,3,3,3,3,3,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
};
unsigned char clock12[12][12] = {
    {0,0,0,1,1,1,1,1,1,0,0,0},
    {0,0,1,2,2,4,2,2,2,1,0,0},
    {0,1,4,2,2,4,2,2,2,4,1,0},
    {1,2,2,2,2,4,2,2,2,2,2,1},
    {1,2,2,2,2,4,2,2,2,2,2,1},
    {1,4,2,2,2,4,4,4,4,4,4,1},
    {1,3,3,3,3,3,3,3,3,3,3,1},
    {1,3,3,3,3,3,3,3,3,3,3,1},
    {0,1,4,3,3,3,3,3,3,4,1,0},
    {0,0,1,3,3,4,3,3,3,1,0,0},
    {0,0,0,1,1,1,1,1,1,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
};
unsigned char clear_icon[12][12] = {
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {0,1,2,2,2,2,2,2,2,2,1,0},
    {0,1,2,2,2,2,2,2,2,2,1,0},
    {0,3,3,3,3,3,3,3,3,3,3,0},
    {0,3,3,3,3,3,3,3,3,3,3,0},
    {0,3,3,3,3,3,3,3,3,3,3,0},
    {0,3,3,3,3,3,3,3,3,3,3,0},
    {0,3,3,3,3,3,3,3,3,3,3,0},
    {0,3,3,3,3,3,3,3,3,3,3,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
};
unsigned char doom_icon[12][12] = {
    {0,0,0,1,1,1,1,1,1,0,0,0},
    {0,0,1,2,2,2,2,2,2,1,0,0},
    {0,1,2,2,1,1,1,1,2,2,1,0},
    {1,2,2,1,3,3,3,3,1,2,2,1},
    {1,2,1,3,3,4,4,3,3,1,2,1},
    {1,2,1,3,4,4,4,4,3,1,2,1},
    {1,2,1,3,3,4,4,3,3,1,2,1},
    {1,2,2,1,3,3,3,3,1,2,2,1},
    {0,1,2,2,1,1,1,1,2,2,1,0},
    {0,0,1,2,2,2,2,2,2,1,0,0},
    {0,0,0,1,1,1,1,1,1,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0}
};
unsigned char calc_icon[12][12] = {
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {1,5,5,5,5,5,5,5,5,5,5,1},
    {1,2,3,3,3,3,3,3,3,3,2,1},
    {1,2,3,4,4,4,4,4,4,3,2,1},
    {1,2,2,2,2,2,2,2,2,2,2,1},
    {1,2,4,4,2,4,4,2,6,6,2,1},
    {1,2,2,2,2,2,2,2,2,2,2,1},
    {1,2,4,4,2,4,4,2,6,6,2,1},
    {1,2,2,2,2,2,2,2,2,2,2,1},
    {1,2,4,4,2,4,4,2,6,6,2,1},
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {0,0,0,0,0,0,0,0,0,0,0,0}
};
unsigned char k_icon[12][12] = {
    {0,0,0,1,1,1,1,1,1,0,0,0},
    {0,0,1,2,2,2,2,2,2,1,0,0},
    {0,1,2,3,3,4,4,5,5,2,1,0},
    {1,2,3,3,4,4,4,5,5,6,2,1},
    {1,2,3,4,4,2,2,5,5,6,2,1},
    {1,2,4,4,2,2,2,2,6,6,2,1},
    {1,7,7,7,2,2,2,2,8,8,7,1},
    {1,7,7,7,8,2,2,8,8,8,7,1},
    {1,7,7,8,8,8,8,8,8,7,7,1},
    {0,1,7,7,8,8,8,8,7,7,1,0},
    {0,0,1,7,7,7,7,7,7,1,0,0},
    {0,0,0,1,1,1,1,1,1,0,0,0}
};
void disk_scanner();
unsigned char disk_icon[12][12] = {
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {1,5,5,5,5,5,5,5,5,5,5,1},
    {1,2,2,3,3,3,3,3,3,2,2,1},
    {1,2,3,3,4,4,3,3,3,3,2,1},
    {1,2,3,4,1,1,3,3,3,3,2,1},
    {1,2,3,3,1,1,3,3,3,3,2,1},
    {1,2,3,3,3,3,3,4,3,3,2,1},
    {1,2,2,3,3,3,4,1,3,2,2,1},
    {1,7,7,7,7,7,7,7,7,7,7,1},
    {1,7,6,6,7,7,7,7,4,7,7,1},
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {0,0,0,0,0,0,0,0,0,0,0,0}
};
// const unsigned char max_font[] = {
//     0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00, // 32 (пробел)
//     0x18,0x18,0x18,0x18,0x18,0x00,0x18,0x00, // 33 !
//     0x24,0x24,0x24,0x00,0x00,0x00,0x00,0x00, // 34 "
//     0x24,0x24,0x7E,0x24,0x7E,0x24,0x24,0x00, // 35 #
//     0x08,0x3E,0x68,0x3C,0x16,0x7C,0x10,0x00, // 36 $
//     0x63,0x64,0x08,0x10,0x20,0x4C,0x66,0x00, // 37 %
//     0x3C,0x66,0x3C,0x38,0x67,0x66,0x3F,0x00, // 38 &
//     0x06,0x0C,0x18,0x00,0x00,0x00,0x00,0x00, // 39 '
//     0x0C,0x18,0x30,0x30,0x30,0x18,0x0C,0x00, // 40 (
//     0x30,0x18,0x0C,0x0C,0x0C,0x18,0x30,0x00, // 41 )
//     0x00,0x66,0x3C,0xFF,0x3C,0x66,0x00,0x00, // 42 *
//     0x00,0x18,0x18,0x7E,0x18,0x18,0x00,0x00, // 43 +
//     0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x30, // 44 ,
//     0x00,0x00,0x00,0x7E,0x00,0x00,0x00,0x00, // 45 -
//     0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x00, // 46 .
//     0x03,0x06,0x0C,0x18,0x30,0x60,0x40,0x00, // 47 /
//     0x3E,0x61,0x65,0x69,0x6D,0x43,0x3E,0x00, // 48 0
//     0x0C,0x1C,0x0C,0x0C,0x0C,0x0C,0x3E,0x00, // 49 1
//     0x3E,0x63,0x06,0x1C,0x30,0x60,0x7F,0x00, // 50 2
//     0x7F,0x06,0x0C,0x1C,0x06,0x63,0x3E,0x00, // 51 3
//     0x1C,0x3C,0x6C,0x6C,0x7F,0x0C,0x1E,0x00, // 52 4
//     0x7F,0x60,0x7E,0x03,0x03,0x63,0x3E,0x00, // 53 5
//     0x1E,0x30,0x60,0x7E,0x63,0x63,0x3E,0x00, // 54 6
//     0x7F,0x43,0x06,0x0C,0x18,0x18,0x18,0x00, // 55 7
//     0x3E,0x63,0x63,0x3E,0x63,0x63,0x3E,0x00, // 56 8
//     0x3E,0x63,0x63,0x7F,0x03,0x06,0x3C,0x00, // 57 9
//     0x00,0x18,0x18,0x00,0x18,0x18,0x00,0x00, // 58 :
//     0x00,0x18,0x18,0x00,0x18,0x18,0x30,0x00, // 59 ;
//     0x0C,0x18,0x30,0x60,0x30,0x18,0x0C,0x00, // 60 <
//     0x00,0x00,0x7E,0x00,0x7E,0x00,0x00,0x00, // 61 =
//     0x30,0x18,0x0C,0x06,0x0C,0x18,0x30,0x00, // 62 >
//     0x3E,0x63,0x06,0x0C,0x18,0x00,0x18,0x00, // 63 ?
//     0x3E,0x63,0x6F,0x6B,0x6B,0x60,0x3E,0x00, // 64 @
//     0x18,0x3C,0x66,0x66,0x7F,0x66,0x66,0x00, // 65 A
//     0x7E,0x63,0x63,0x7C,0x63,0x63,0x7E,0x00, // 66 B
//     0x3E,0x63,0x60,0x60,0x60,0x63,0x3E,0x00, // 67 C
//     0x7C,0x66,0x63,0x63,0x63,0x66,0x7C,0x00, // 68 D
//     0x7F,0x60,0x60,0x7C,0x60,0x60,0x7F,0x00, // 69 E
//     0x7F,0x60,0x60,0x7C,0x60,0x60,0x60,0x00, // 70 F
//     0x3E,0x63,0x60,0x6F,0x63,0x63,0x3E,0x00, // 71 G
//     0x66,0x66,0x66,0x7F,0x66,0x66,0x66,0x00, // 72 H
//     0x7E,0x18,0x18,0x18,0x18,0x18,0x7E,0x00, // 73 I
//     0x1F,0x0C,0x0C,0x0C,0x0C,0x6C,0x38,0x00, // 74 J
//     0x66,0x6C,0x78,0x70,0x78,0x6C,0x66,0x00, // 75 K
//     0x60,0x60,0x60,0x60,0x60,0x60,0x7F,0x00, // 76 L
//     0x63,0x77,0x7F,0x6B,0x63,0x63,0x63,0x00, // 77 M
//     0x63,0x73,0x7B,0x6F,0x67,0x63,0x63,0x00, // 78 N
//     0x3E,0x63,0x63,0x63,0x63,0x63,0x3E,0x00, // 79 O
//     0x7E,0x63,0x63,0x7E,0x60,0x60,0x60,0x00, // 80 P
//     0x3E,0x63,0x63,0x63,0x6B,0x66,0x3D,0x00, // 81 Q
//     0x7E,0x63,0x63,0x7E,0x70,0x6C,0x66,0x00, // 82 R
//     0x3E,0x63,0x60,0x3E,0x03,0x63,0x3E,0x00, // 83 S
//     0x7F,0x18,0x18,0x18,0x18,0x18,0x18,0x00, // 84 T
//     0x66,0x66,0x66,0x66,0x66,0x66,0x3E,0x00, // 85 U
//     0x66,0x66,0x66,0x66,0x66,0x3C,0x18,0x00, // 86 V
//     0x63,0x63,0x63,0x6B,0x7F,0x77,0x63,0x00, // 87 W
//     0x63,0x63,0x34,0x1C,0x34,0x63,0x63,0x00, // 88 X
//     0x66,0x66,0x66,0x3C,0x18,0x18,0x18,0x00, // 89 Y
//     0x7F,0x03,0x06,0x0C,0x18,0x30,0x7F,0x00, // 90 Z
//     0x3C,0x30,0x30,0x30,0x30,0x30,0x3C,0x00, // 91 [
//     0x00,0x40,0x20,0x10,0x08,0x04,0x02,0x00, // 92 \
//     |
//     0x3C,0x0C,0x0C,0x0C,0x0C,0x0C,0x3C,0x00, // 93 ]
//     0x14,0x22,0x00,0x00,0x00,0x00,0x00,0x00, // 94 ^
//     0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xFF, // 95 _
//     0x18,0x18,0x0C,0x00,0x00,0x00,0x00,0x00, // 96 `
//     0x00,0x00,0x3E,0x03,0x3F,0x63,0x3D,0x00, // 97 a
//     0x60,0x60,0x7C,0x66,0x63,0x66,0x7C,0x00, // 98 b
//     0x00,0x00,0x3E,0x60,0x60,0x63,0x3E,0x00, // 99 c
//     0x03,0x03,0x3F,0x63,0x63,0x63,0x3D,0x00, // 100 d
//     0x00,0x00,0x3E,0x63,0x7F,0x60,0x3E,0x00, // 101 e
//     0x1C,0x36,0x30,0x78,0x30,0x30,0x78,0x00, // 102 f
//     0x00,0x00,0x3D,0x63,0x63,0x3F,0x03,0x3E, // 103 g
//     0x60,0x60,0x7C,0x66,0x63,0x66,0x66,0x00, // 104 h
//     0x18,0x00,0x38,0x18,0x18,0x18,0x3C,0x00, // 105 i
//     0x06,0x00,0x0E,0x06,0x06,0x06,0x06,0x3C, // 106 j
//     0x60,0x60,0x66,0x6C,0x78,0x6C,0x66,0x00, // 107 k
//     0x38,0x18,0x18,0x18,0x18,0x18,0x3C,0x00, // 108 l
//     0x00,0x00,0x66,0x7F,0x6B,0x63,0x63,0x00, // 109 m
//     0x00,0x00,0x7C,0x66,0x63,0x66,0x66,0x00, // 110 n
//     0x00,0x00,0x3E,0x63,0x63,0x63,0x3E,0x00, // 111 o
//     0x00,0x00,0x7C,0x66,0x63,0x7C,0x60,0x60, // 112 p
//     0x00,0x00,0x3D,0x63,0x63,0x3F,0x03,0x03, // 113 q
//     0x00,0x00,0x7C,0x66,0x60,0x60,0x60,0x00, // 114 r
//     0x00,0x00,0x3E,0x60,0x3E,0x03,0x3E,0x00, // 115 s
//     0x30,0x30,0x7C,0x30,0x30,0x34,0x18,0x00, // 116 t
//     0x00,0x00,0x63,0x63,0x63,0x66,0x3D,0x00, // 117 u
//     0x00,0x00,0x63,0x63,0x63,0x3C,0x18,0x00, // 118 v
//     0x00,0x00,0x63,0x63,0x6B,0x7F,0x36,0x00, // 119 w
//     0x00,0x00,0x63,0x34,0x1C,0x34,0x63,0x00, // 120 x
//     0x00,0x00,0x63,0x63,0x63,0x3F,0x03,0x3E, // 121 y
//     0x00,0x00,0x7F,0x0C,0x18,0x30,0x7F,0x00, // 122 z
//     0x0E,0x18,0x18,0x30,0x18,0x18,0x0E,0x00, // 123 {
//     0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x00, // 124 |
//     0x70,0x18,0x18,0x0C,0x18,0x18,0x70,0x00, // 125 }
//     0x76,0xDC,0x00,0x00,0x00,0x00,0x00,0x00  // 126 ~
// };
const unsigned char max_font[] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00, // 32 (пробел)
    0x10,0x10,0x10,0x10,0x10,0x00,0x10,0x00, // 33 !
    0x28,0x28,0x28,0x00,0x00,0x00,0x00,0x00, // 34 "
    0x28,0x28,0x7C,0x28,0x7C,0x28,0x28,0x00, // 35 #
    0x10,0x3C,0x50,0x38,0x14,0x78,0x10,0x00, // 36 $
    0x62,0x64,0x08,0x10,0x20,0x4C,0x8C,0x00, // 37 %
    0x30,0x48,0x30,0x54,0x48,0x48,0x34,0x00, // 38 &
    0x10,0x10,0x20,0x00,0x00,0x00,0x00,0x00, // 39 '
    0x08,0x10,0x20,0x20,0x20,0x10,0x08,0x00, // 40 (
    0x20,0x10,0x08,0x08,0x08,0x10,0x20,0x00, // 41 )
    0x00,0x28,0x10,0x7C,0x10,0x28,0x00,0x00, // 42 *
    0x00,0x10,0x10,0x7C,0x10,0x10,0x00,0x00, // 43 +
    0x00,0x00,0x00,0x00,0x00,0x10,0x10,0x20, // 44 ,
    0x00,0x00,0x00,0x7C,0x00,0x00,0x00,0x00, // 45 -
    0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x00, // 46 .
    0x04,0x08,0x08,0x10,0x20,0x20,0x40,0x00, // 47 /
    0x38,0x44,0x4C,0x54,0x64,0x44,0x38,0x00, // 48 0
    0x10,0x30,0x10,0x10,0x10,0x10,0x38,0x00, // 49 1
    0x38,0x44,0x04,0x18,0x20,0x40,0x7C,0x00, // 50 2
    0x38,0x44,0x04,0x18,0x04,0x44,0x38,0x00, // 51 3
    0x08,0x18,0x28,0x48,0x7C,0x08,0x08,0x00, // 52 4
    0x7C,0x40,0x78,0x04,0x04,0x44,0x38,0x00, // 53 5
    0x18,0x20,0x40,0x78,0x44,0x44,0x38,0x00, // 54 6
    0x7C,0x04,0x08,0x10,0x20,0x20,0x20,0x00, // 55 7
    0x38,0x44,0x44,0x38,0x44,0x44,0x38,0x00, // 56 8
    0x38,0x44,0x44,0x3C,0x04,0x08,0x30,0x00, // 57 9
    0x00,0x10,0x10,0x00,0x10,0x10,0x00,0x00, // 58 :
    0x00,0x10,0x10,0x00,0x10,0x10,0x20,0x00, // 59 ;
    0x08,0x10,0x20,0x40,0x20,0x10,0x08,0x00, // 60 <
    0x00,0x00,0x7C,0x00,0x7C,0x00,0x00,0x00, // 61 =
    0x20,0x10,0x08,0x04,0x08,0x10,0x20,0x00, // 62 >
    0x38,0x44,0x04,0x18,0x10,0x00,0x10,0x00, // 63 ?
    0x38,0x44,0x5C,0x54,0x5C,0x40,0x38,0x00, // 64 @
    0x10,0x28,0x44,0x44,0x7C,0x44,0x44,0x00, // 65 A
    0x78,0x44,0x44,0x78,0x44,0x44,0x78,0x00, // 66 B
    0x38,0x44,0x40,0x40,0x40,0x44,0x38,0x00, // 67 C
    0x70,0x48,0x44,0x44,0x44,0x48,0x70,0x00, // 68 D
    0x7C,0x40,0x40,0x78,0x40,0x40,0x7C,0x00, // 69 E
    0x7C,0x40,0x40,0x78,0x40,0x40,0x40,0x00, // 70 F
    0x38,0x44,0x40,0x5C,0x44,0x44,0x38,0x00, // 71 G
    0x44,0x44,0x44,0x7C,0x44,0x44,0x44,0x00, // 72 H
    0x38,0x10,0x10,0x10,0x10,0x10,0x38,0x00, // 73 I
    0x1C,0x08,0x08,0x08,0x08,0x48,0x30,0x00, // 74 J
    0x44,0x48,0x50,0x60,0x50,0x48,0x44,0x00, // 75 K
    0x40,0x40,0x40,0x40,0x40,0x40,0x7C,0x00, // 76 L
    0x44,0x6C,0x54,0x44,0x44,0x44,0x44,0x00, // 77 M
    0x44,0x64,0x54,0x4C,0x44,0x44,0x44,0x00, // 78 N
    0x38,0x44,0x44,0x44,0x44,0x44,0x38,0x00, // 79 O
    0x78,0x44,0x44,0x78,0x40,0x40,0x40,0x00, // 80 P
    0x38,0x44,0x44,0x44,0x54,0x48,0x34,0x00, // 81 Q
    0x78,0x44,0x44,0x78,0x50,0x48,0x44,0x00, // 82 R
    0x38,0x44,0x40,0x38,0x04,0x44,0x38,0x00, // 83 S
    0x7C,0x10,0x10,0x10,0x10,0x10,0x10,0x00, // 84 T
    0x44,0x44,0x44,0x44,0x44,0x44,0x38,0x00, // 85 U
    0x44,0x44,0x44,0x44,0x28,0x28,0x10,0x00, // 86 V
    0x44,0x44,0x44,0x44,0x54,0x6C,0x44,0x00, // 87 W
    0x44,0x44,0x28,0x10,0x28,0x44,0x44,0x00, // 88 X
    0x44,0x44,0x28,0x10,0x10,0x10,0x10,0x00, // 89 Y
    0x7C,0x04,0x08,0x10,0x20,0x40,0x7C,0x00, // 90 Z
    0x38,0x20,0x20,0x20,0x20,0x20,0x38,0x00, // 91 [
    0x40,0x20,0x20,0x10,0x08,0x08,0x04,0x00, // 92 (backslash)
    0x38,0x08,0x08,0x08,0x08,0x08,0x38,0x00, // 93 ]
    0x10,0x28,0x44,0x00,0x00,0x00,0x00,0x00, // 94 ^
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x7E, // 95 _
    0x20,0x10,0x08,0x00,0x00,0x00,0x00,0x00, // 96 `
    0x00,0x00,0x38,0x04,0x3C,0x44,0x3C,0x00, // 97 a
    0x40,0x40,0x78,0x44,0x44,0x44,0x78,0x00, // 98 b
    0x00,0x00,0x38,0x44,0x40,0x44,0x38,0x00, // 99 c
    0x04,0x04,0x3C,0x44,0x44,0x44,0x3C,0x00, // 100 d
    0x00,0x00,0x38,0x44,0x7C,0x40,0x38,0x00, // 101 e
    0x18,0x24,0x20,0x78,0x20,0x20,0x20,0x00, // 102 f
    0x00,0x3C,0x44,0x38,0x40,0x38,0x44,0x38, // 103 g
    0x40,0x40,0x78,0x44,0x44,0x44,0x44,0x00, // 104 h
    0x10,0x00,0x30,0x10,0x10,0x10,0x38,0x00, // 105 i
    0x08,0x00,0x18,0x08,0x08,0x08,0x48,0x30, // 106 j
    0x40,0x40,0x48,0x50,0x60,0x50,0x48,0x00, // 107 k
    0x30,0x10,0x10,0x10,0x10,0x10,0x38,0x00, // 108 l
    0x00,0x00,0x68,0x54,0x54,0x44,0x44,0x00, // 109 m
    0x00,0x00,0x78,0x44,0x44,0x44,0x44,0x00, // 110 n
    0x00,0x00,0x38,0x44,0x44,0x44,0x38,0x00, // 111 o
    0x00,0x00,0x78,0x44,0x44,0x78,0x40,0x40, // 112 p
    0x00,0x00,0x3C,0x44,0x44,0x3C,0x04,0x04, // 113 q
    0x00,0x00,0x58,0x64,0x40,0x40,0x40,0x00, // 114 r
    0x00,0x00,0x3C,0x40,0x38,0x04,0x78,0x00, // 115 s
    0x20,0x20,0x78,0x20,0x20,0x24,0x18,0x00, // 116 t
    0x00,0x00,0x44,0x44,0x44,0x44,0x38,0x00, // 117 u
    0x00,0x00,0x44,0x44,0x44,0x28,0x10,0x00, // 118 v
    0x00,0x00,0x44,0x44,0x54,0x54,0x28,0x00, // 119 w
    0x00,0x00,0x44,0x28,0x10,0x28,0x44,0x00, // 120 x
    0x00,0x00,0x44,0x44,0x3C,0x04,0x38,0x00, // 121 y
    0x00,0x00,0x7C,0x08,0x10,0x20,0x7C,0x00, // 122 z
    0x18,0x20,0x20,0x40,0x20,0x20,0x18,0x00, // 123 {
    0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x00, // 124 |
    0x30,0x08,0x08,0x04,0x08,0x08,0x30,0x00, // 125 }
    0x32,0x4C,0x00,0x00,0x00,0x00,0x00,0x00  // 126 ~
};
int win_w = 1280;
int win_h = 25;
int pos_x = 640;
int pos_y = 360;
int theme = 1;
int x_render = 1280;
int y_render = 720;
int w_mode = 0;
int pad_x = 0;
int pad_y = 0;
int pad_w = 60, pad_h = 20;
int ball_x = 500, ball_y = 360;
int ball_dx = 3;
int ball_dy = 3;
int ball_size = 8;
int game = 0;
int collisions = 0;
int drag = 2;
int textid = 0;
int textid2 = 0;
char ftext2[15] = {0};
char ftext[1000] = {0};
int fid = 0;
int tail = 0;
int repeats = 1;
int sectors = 5000;
int createdFiles = 0;
unsigned char raw_min2;
int ready_min = 0;
int currentMin = 0;
int disk_exists = 1;
int timer = 0;
int menuOpened = 0;
int show_box = 0;
int mouse_speed = 2;
int cursor_speed_counter = 2;
int scr = 1;
int shift = 0;
int busy = 0;
int win2_x = 160;
int win2_y = 177;
int win2_w = 970;
int win2_h = 509;
int is_drag = 0;
int help_opened = 0;
int info_opened = 0;
int notepad_opened = 0;
int explorer_opened = 0;
int pong_opened = 0;
int power_opened = 0;
int pass_opened = 0;
int panel_opened = 0;
int open1 = 0;
int open2 = 0;
int open3 = 0;
int app_opened = 0;
int cube_opened = 0;
int net_opened = 0;
void cube_app();
char cpu_name[49];
char ram[32];
char fs_msg[32];
char file_output[700];
int glitch = 0;
int glitch_timer = 0;
int glitch_speed = 12345; 
int is_moving = 0;
void get_cpu(char* buffer);
void net_app();
unsigned short rgb565(int r, int g, int b);
unsigned char REAL_BPP = 16;
int was_ee = 0;
int sound = 1;
int synth_opened = 0;
void synth_app();
int uptime_sec = 0;
int last_rtc_sec = -1;
int exp_select = 0;
int show_snow = 0;
int system_delay = 0;
int starfield = 1;
int star_x[120];
int star_y[120];
int star_z[120];
int stars_inited = 0;
void os_start(unsigned long multiboot_info_address, unsigned long magic);
void update_starfield();
int was_scan = 0;
int scan_opened = 0;
int so_screen = 1;
int was_so_d = 0;
int was_so_e = 0;
int night_light = 0;
int matrix_rain = 0;
int mat_y[80];
int mat_speed[80];
int mat_inited = 0;
int mat_tick = 0;
void update_matrix();
void draw_calc(char* expr, char* res);
void calc();
void delete_file(int sec);
int ctrl = 0;
void copy_file(int sec);
void kaleidoscope();
unsigned short get_bg_color(int y) {
    if (theme == 1) { return rgb565(2 + (y / 90), 8 + (y / 24), 14 + (y / 42)); }
    if (theme == 2) { return rgb565(12 + (y / 45), 2 + (y / 90), 8 + (y / 45)); }
    if (theme == 3) { return rgb565(16 + (y / 50), 8 + (y / 30), 2 + (y / 90)); }
    if (theme == 4) { return rgb565(16 + (y / 70), 16 + (y / 36), 18 + (y / 90)); }
    if (theme == 5) { return rgb565(0 + (y / 240), 22 + (y / 20), 12 + (y / 55)); }
    if (theme == 6) { return rgb565(2 + (y / 100), 14 + (y / 22), 6 + (y / 65)); }
    if (theme == 7) { return rgb565(14 + (y / 45), 4 + (y / 24), 10 + (y / 50)); }
    if (theme == 8) { return rgb565(17 + (y / 65), 24 + (y / 28), 4 + (y / 65)); }
    if (theme == 9) { return rgb565(7 + (y / 65), 0, 1); }
    if (theme == 10) { return rgb565(1 + (y / 300), 2 + (y / 160), 2 + (y / 180)); }
    if (theme == 11) { return rgb565(0 + (y / 140), 4 + (y / 14), 12 + (y / 38)); }
    if (theme == 12) { return rgb565(8 + (y / 32), 0 + (y / 120), 14 + (y / 38)); }
    if (theme == 13) { return rgb565(0 + (y / 90), 6 + (y / 12), 1); }
    if (theme == 14) { return rgb565(4 + (y / 38), 0 + (y / 80), 10 + (y / 35)); }
    if (theme == 15) {
        if (y < 420) {
            return rgb565(6 + (y / 25), 0, 14 + (y / 45));
        }
        else {
            return rgb565(22 + ((y - 420) / 35), 2 + ((y - 420) / 10), 24 - ((y - 420) / 15));
        }
    }
    if (theme == 16) { return rgb565(4 + (y / 28), 0, 1 + (y / 120)); }
    if (theme == 17) { return rgb565(0 + (y / 80), 8 + (y / 13), 6 + (y / 32)); }
    if (theme == 18) { return rgb565(10 + (y / 35), 1 + (y / 18), 2); }
    if (theme == 19) { return rgb565(0, 1 + (y / 22), 3 + (y / 32)); }
    if (theme == 20) { return rgb565(0 + (y / 34), 38 - (y / 22), 18 + (y / 60)); }
    if (theme == 21) {
        if (y < 450) {
            return rgb565(3 + (y / 30), 0, 0);
        }
        else {
            return rgb565(18 + ((y - 450) / 22), (y - 450) / 28, 0);
        }
    }
    if (theme == 22) {
        if (y < 420) {
            return rgb565(0, 1 + (y / 140), 0);
        }
        else {
            return rgb565(0, 4 + ((y - 420) / 22), 1 + ((y - 420) / 140));
        }
    }
    return 0x10A2;
}
void kmain(unsigned long multiboot_info_address, unsigned long magic) {
    os_start(multiboot_info_address, magic); draw_window(); drag = 0; //start of os, desktop render
    unsigned char packet[3];
    while(1) {
        if (glitch == 1) { //glitch effect
            glitchvoid();
            update_screen();
        }
        if (matrix_rain == 1 && drag == 0 && menuOpened == 0 && glitch == 0) {
            prev_cursor();
            update_matrix();
            draw_cursor(pos_x, pos_y);
        }
        if (starfield == 1 && drag == 0 && menuOpened == 0 && glitch == 0) {
            prev_cursor();
            update_starfield();
            draw_cursor(pos_x, pos_y);
        }
        if (drag == 0 && menuOpened == 0) { //screensaver
            timer++;
        }
        if (timer >= 24000 && scr == 1 && menuOpened == 0) {
            screensaver();
        }
        else if (timer >= 120000 && scr == 0) {
            timer = 0;
        }
        outb(0x70, 0x0A); //time actions
        if ((inb(0x71) & 0x80) == 0) {
            unsigned char raw_min = read_rtc_register(0x02);
            int m = bcd_to_binary(raw_min);
            if (currentMin != m && drag == 0) {
                currentMin = m;
                draw_window();
            }
            unsigned char raw_sec2 = read_rtc_register(0x00);
            int s = bcd_to_binary(raw_sec2);
            if (last_rtc_sec == -1) {
                last_rtc_sec = s;
            }
            else if (last_rtc_sec != s) {
                last_rtc_sec = s;
                uptime_sec++;
            }
        }
        unsigned char status = inb(0x64); //keyboard and mouse
        if (status & 0x01) {
            if (status & 0x20 && w_mode == 0 && glitch == 0) {
                packet[0] = inb(0x60);
                if ((packet[0] & 0x08) == 0) {continue;}
                int timeout = 100000;
                while (!(inb(0x64) & 0x01) &&  timeout--);
                packet[1] = inb(0x60);
                timeout = 100000;
                while (!(inb(0x64) & 0x01) &&  timeout--);
                packet[2] = inb(0x60);
                int sign_x = packet[0] & 0x10;
                int sign_y = packet[0] & 0x20;
                int click = packet[0] & 0x01;
                int delta_x = packet[1];
                int delta_y = packet[2];
                if (sign_x) delta_x |= 0xFFFFFF00;
                if (sign_y) delta_y |= 0xFFFFFF00;
                if ((delta_x > -100 && delta_x < 100) && (delta_y > -100 && delta_y < 100)) {
                    if (delta_x != 0 || delta_y != 0) {
                        if (tail == 0) { prev_cursor(); }
                        timer = 0;
                        if (mouse_speed != 0) { pos_x += delta_x / mouse_speed; }
                        else { pos_x += delta_x; }
                        if (mouse_speed != 0) { pos_y -= delta_y / mouse_speed; }
                        else { pos_y -= delta_y; }
                        if (pos_x > 1278) {pos_x = 1278;}
                        if (pos_x < 0) {pos_x = 0;}
                        if (pos_y > 719) {pos_y = 719;}
                        if (pos_y < 0) {pos_y = 0;}
                        draw_cursor(pos_x, pos_y);
                    }
                    if (click == 0 && menuOpened == 0 && show_box == 0 && pos_x <= 25 && pos_y >= 695 && drag == 0) {
                        show_box = 1;
                        for (int y = 670; y < 690; y++) {
                            for (int x = 20; x < 70; x++) {
                                if (((x + y) & 1) == 0) {
                                    gfx_memory[y * x_render + x] = 0x31A6;
                                }
                            }
                        }
                        print_string("Menu", 33, 677, 0x0000);
                        print_string("Menu", 32, 676, 0xFFFF);
                    }
                    else if (pos_x > 25 || pos_y < 695 && drag == 0 || click == 1) {
                        if (show_box == 1) {
                            show_box = 0;
                            draw_window();
                        }
                    }
                    if (click == 1 && menuOpened == 0 && delta_x == 0 && delta_y == 0) { // MOUSE CLICKS
                        if (pos_x <= 25 && pos_y >= 695 && drag == 0)  {
                            menuOpened = 1;
                            draw_menu();
                        }
                    }
                    else if (click == 1 && drag == 1) {
                        if (click == 1 && is_drag != 1 && pos_x >= win2_x && pos_x <= (win2_x + win2_w) && pos_y >= win2_y && pos_y <= (win2_y + 15)) {
                            is_drag = 1;
                            prev_cursor();
                            draw_window();
                            update_screen();
                        }
                        if (is_drag == 1) {
                            prev_cursor();
                            is_moving = 1;
                            unsigned short top_bg = get_bg_color(win2_y);
                            unsigned short bot_bg = get_bg_color(win2_y + win2_h - 1);
                            for (int x = win2_x; x < win2_x + win2_w; x++) {
                                gfx_memory[win2_y * x_render + x] = top_bg;
                                gfx_memory[(win2_y + win2_h - 1) * x_render + x] = bot_bg;
                            }
                            for (int y = win2_y; y < win2_y + win2_h; y++) {
                                unsigned short side_bg = get_bg_color(y);
                                gfx_memory[y * x_render + win2_x] = side_bg;
                                gfx_memory[y * x_render + (win2_x + win2_w - 1)] = side_bg;
                            }
                            win2_x = pos_x - (win2_w / 2);
                            win2_y = pos_y - 7;
                            if (win2_x < 0) { win2_x = 0; }
                            if (win2_y < 0) { win2_y = 0; }
                            if (win2_x + win2_w > 1280) { win2_x = 1280 - win2_w; }
                            if (win2_y + win2_h > 695) { win2_y = 695 - win2_h; }
                            for (int x = win2_x; x < win2_x + win2_w; x++) {
                                gfx_memory[win2_y * x_render + x] = 0xC618;
                                gfx_memory[(win2_y + win2_h - 1) * x_render + x] = 0xC618;
                            }
                            for (int y = win2_y; y < win2_y + win2_h; y++) {
                                gfx_memory[y * x_render + win2_x] = 0xC618;
                                gfx_memory[y * x_render + (win2_x + win2_w - 1)] = 0xC618;
                            }
                            draw_cursor(pos_x, pos_y);
                            draw_expbtn(25, 432);
                        }
                    }
                    else if (click == 0 && is_drag == 1) {
                        is_moving = 0;
                        is_drag = 0;
                        pos_y += 100;
                        draw_window();
                        render_win();
                        if (explorer_opened == 1) { open_explorer(); }
                        if (drag == 1) { draw_cursor(pos_x, pos_y); }
                        update_screen();
                    }
                    else if (click == 1 && delta_x == 0 && delta_y == 0 && is_moving == 0) {
                        if (pos_x <= 25 && pos_y >= 695 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y >= 350 && pos_y < 380 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            help();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 380 && pos_y <= 400 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            cpu_win();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 400 && pos_y <= 420 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            filew();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 420 && pos_y <= 440 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            open_explorer();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 440 && pos_y <= 460 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            pong();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 460 && pos_y <= 480 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            power();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 480 && pos_y <= 500 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            pass();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 500 && pos_y <= 520 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            control_panel();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 520 && pos_y <= 540 && menuOpened == 1)  {
                            menuOpened = 0;
                            pos_x = 0; pos_y = 0; // (в блоке клавиатуры этих двух строк нет — не страшно)
                            glitch = 1;
                            draw_window();
                            glitchvoid();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 540 && pos_y <= 560 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            cube_app();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 560 && pos_y <= 580 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            net_app();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 580 && pos_y <= 600 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            synth_app();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 600 && pos_y <= 620 && menuOpened == 1 && doom_elf_addr != 0)  {
                            menuOpened = 0;
                            draw_window();
                            load_elf(doom_elf_addr);
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 620 && pos_y <= 640 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            disk_scanner();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 640 && pos_y <= 660 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            calc();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 660 && pos_y <= 680 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            kaleidoscope();
                        }
                    }
                    if (pos_x <= 110 && pos_y <= 40 && menuOpened == 0 && drag == 0 && click == 1 && delta_x == 0 && delta_y == 0) {
                        exp_select = 0;
                        draw_window();
                        open_explorer();
                    }
                    if (pos_x <= 110 && pos_y <= 40 && menuOpened == 0 && drag == 0 && click == 0) {
                        if (exp_select == 0) {
                            prev_cursor();
                            for (int y = 0; y < 40; y++) {
                                for (int x = 0; x < 110; x++) {
                                    if (((x + y) & 1) == 0) {
                                        gfx_memory[y * x_render + x] = 0x5AEB;
                                    }
                                }
                            }
                            draw_expbtn(25, 432);
                            draw_cursor(pos_x, pos_y);
                            exp_select = 1;
                        }
                    }
                    else if (exp_select == 1) {
                        draw_window();
                        exp_select = 0;
                    }
                }   
            }
            else {
                unsigned char check_mouse = inb(0x64);
                if (check_mouse & 0x20) {
                    inb(0x60);
                    continue;
                }
                unsigned char scan_code = inb(0x60);
                if (scan_code == 0x2A || scan_code == 0x36) { shift = 1; }
                else if (scan_code == 0xAA || scan_code == 0xB6) { shift = 0; }
                if (scan_code == 0x1D) { ctrl = 1; }
                else if (scan_code == 0x9D) { ctrl = 0; }
                if (scan_code >= 0x80 && synth_opened == 1) {
                    no_sound();
                }
                if (scan_code < 0x80 && w_mode == 0 && drag != 2) { // KEYBOARD CLICKS
                    timer = 0;
                    char ascii_char = scan_code_to_ascii(scan_code);
                    if (menuOpened == 0 && show_box == 0 && pos_x <= 25 && pos_y >= 695 && drag == 0) {
                        show_box = 1;
                        for (int y = 670; y < 690; y++) {
                            for (int x = 20; x < 70; x++) {
                                if (((x + y) & 1) == 0) {
                                    gfx_memory[y * x_render + x] = 0x31A6;
                                }
                            }
                        }
                        print_string("Menu", 33, 677, 0x0000);
                        print_string("Menu", 32, 676, 0xFFFF);
                    }
                    else if (pos_x > 25 || pos_y < 695 && drag == 0 || ascii_char == 'e') {
                        if (show_box == 1) {
                            show_box = 0;
                            draw_window();
                        }
                    }
                    if (ascii_char == '1' && power_opened == 1) {
                        shutdown();
                        power_opened = 0;
                    }
                    if (ascii_char == '2' && power_opened == 1) {
                        reboot();
                        power_opened = 0;
                    }
                    if (explorer_opened == 1 && ascii_char >= '0' && ascii_char <= '9') {
                        int idx = (ascii_char == '0') ? 9 : (ascii_char - '1');
                        int target_sec = 5000 + idx;
                        if (shift == 1) {
                            delete_file(target_sec);
                            open_explorer();
                        }
                        else if (ctrl == 1) {
                            copy_file(target_sec);
                            open_explorer();
                        }
                        else {
                            pos_x = 0; pos_y = 0;
                            draw_window();
                            open_file(target_sec);
                        }
                    }
                    if (ascii_char == '5' && panel_opened == 1 && shift == 1) {
                        tail = 1;
                        control_panel();
                    }
                    if (ascii_char == '6' && shift == 1 && panel_opened == 1) {
                        tail = 0;
                        draw_window();
                        control_panel();
                    }
                    if (ascii_char == 'E') {
                        win2_x = 160; win2_y = 177;
                        drag = 0;
                        help_opened = 0;
                        explorer_opened = 0;
                        power_opened = 0;
                        menuOpened = 0;
                        panel_opened = 0;
                        pong_opened = 0;
                        notepad_opened = 0;
                        info_opened = 0;
                        pass_opened = 0;
                        open1 = 0;
                        open2 = 0;
                        open3 = 0;
                        app_opened = 0;
                        was_ee = 0;
                        synth_opened = 0;
                        scan_opened = 0;
                        was_scan = 0;
                        draw_window();
                        //play_sound(150); sleep(70); no_sound(); sleep(50); play_sound(100); sleep (70); no_sound();
                    }
                    if (ascii_char == '=' && panel_opened == 1 && shift == 1 && is_moving == 0 && theme < 22) {
                        theme++;
                        char savethstr[16];
                        int_str(theme, savethstr);
                        write(savethstr, 5015);
                        pos_y = 0; pos_x = 0;
                        draw_window();
                        control_panel();
                    }
                    if (ascii_char == '-' && panel_opened == 1 && shift == 1 && is_moving == 0 && theme > 1) {
                        theme--;
                        char savethstr[16];
                        int_str(theme, savethstr);
                        write(savethstr, 5015);
                        pos_y = 0; pos_x = 0;
                        draw_window();
                        control_panel();
                    }
                    if (ascii_char == 'm' && panel_opened == 1 && shift == 1 && demo_elf_addr != 0) {
                        load_elf(demo_elf_addr);
                    }
                    if (shift == 1 && ascii_char == 'l' && drag == 0 && disk_exists == 1) {
                        textid2 = 0;
                        for (int i = 0; i < 15; i++) {
                            ftext2[i] = '\0';
                        }
                        login_screen();
                    }
                    if (ascii_char == 'U' && pos_y > 12) {
                        if (tail == 0) { prev_cursor(); }
                        pos_y -= 10;
                        draw_cursor(pos_x, pos_y);
                    }
                    if (ascii_char == 'D' && pos_y < 708) {
                        if (tail == 0) { prev_cursor(); }
                        pos_y += 10;
                        draw_cursor(pos_x, pos_y);
                    }
                    if (ascii_char == 'R' && pos_x < 1268) {
                        if (tail == 0) { prev_cursor(); }
                        pos_x += 10;
                        draw_cursor(pos_x, pos_y);
                    }
                    if (ascii_char == 'L' && pos_x > 12) {
                        if (tail == 0) { prev_cursor(); }
                        pos_x -= 10;
                        draw_cursor(pos_x, pos_y);
                    }
                    if (ascii_char == 'e' && is_moving == 0) {
                        if (pos_x <= 25 && pos_y >= 695)  {
                            if (menuOpened == 0 && drag == 0) {
                                draw_menu();
                            }
                            else if (drag == 0 && menuOpened == 1) {
                                menuOpened = 0;
                                draw_window();
                            }
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y >= 350 && pos_y < 380 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            help();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 380 && pos_y <= 400 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            cpu_win();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 400 && pos_y <= 420 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            filew();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 420 && pos_y <= 440 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            open_explorer();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 440 && pos_y <= 460 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            pong();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 460 && pos_y <= 480 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            power();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 480 && pos_y <= 500 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            pass();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 500 && pos_y <= 520 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            control_panel();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 520 && pos_y <= 540 && menuOpened == 1)  {
                            menuOpened = 0;
                            pos_x = 0; pos_y = 0;
                            glitch = 1;
                            draw_window();
                            glitchvoid();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 540 && pos_y <= 560 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            cube_app();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 560 && pos_y <= 580 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            net_app();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 580 && pos_y <= 600 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            synth_app();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 600 && pos_y <= 620 && menuOpened == 1 && doom_elf_addr != 0)  {
                            menuOpened = 0;
                            draw_window();
                            load_elf(doom_elf_addr);
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 620 && pos_y <= 640 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            disk_scanner();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 640 && pos_y <= 660 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            calc();
                        }
                        if (pos_x >= 0 && pos_x <= 250 && pos_y > 660 && pos_y <= 680 && menuOpened == 1)  {
                            menuOpened = 0;
                            draw_window();
                            kaleidoscope();
                        }
                    }
                    if (ascii_char == '1' && synth_opened == 1) {
                        play_sound(100);
                    }
                    else if (ascii_char == '2' && synth_opened == 1) {
                        play_sound(200);
                    }
                    else if (ascii_char == '3' && synth_opened == 1) {
                        play_sound(300);
                    }
                    else if (ascii_char == '4' && synth_opened == 1) {
                        play_sound(400);
                    }
                    else if (ascii_char == '5' && synth_opened == 1) {
                        play_sound(500);
                    }
                    else if (ascii_char == '6' && synth_opened == 1) {
                        play_sound(600);
                    }
                    else if (ascii_char == '7' && synth_opened == 1) {
                        play_sound(700);
                    }
                    else if (ascii_char == '8' && synth_opened == 1) {
                        play_sound(800);
                    }
                    else if (ascii_char == '9' && synth_opened == 1) {
                        play_sound(900);
                    }
                    else if (ascii_char == '0' && synth_opened == 1) {
                        play_sound(1000);
                    }
                    else if (ascii_char == 'a' && synth_opened == 1) {
                        play_sound(988); sleep(80); play_sound(1318); sleep(220); no_sound();
                        no_sound();
                    }
                    else if (ascii_char == 's' && synth_opened == 1) {
                        for (int f = 1400; f > 250; f -= 60) {
                            play_sound(f);
                            sleep(8);
                        }
                        no_sound();
                    }
                    else if (ascii_char == 'd' && synth_opened == 1) {
                        for (int i = 0; i < 6; i++) {
                            play_sound(900); sleep(45);
                            play_sound(650); sleep(45);
                        }
                        no_sound();
                    }
                    else if (ascii_char == 'f' && synth_opened == 1) {
                        int notes[6] = {523, 659, 784, 1046, 784, 1046};
                        for (int i = 0; i < 6; i++) {
                            play_sound(notes[i]);
                            sleep(75);
                        }
                        no_sound();
                    }
                    else if (ascii_char == 'g' && synth_opened == 1) {
                        play_sound(440); sleep(120); no_sound(); sleep(30);
                        play_sound(440); sleep(120); no_sound(); sleep(30);
                        play_sound(440); sleep(120); no_sound(); sleep(30);
                        play_sound(349); sleep(90);
                        play_sound(523); sleep(45);
                        play_sound(440); sleep(180);
                        no_sound();
                    }
                    else if (ascii_char == 'h' && synth_opened == 1) {
                        play_sound(100); sleep(150); play_sound(200); sleep(150); play_sound(400); sleep(150); play_sound(600); sleep(150); play_sound(50); sleep(200); no_sound();
                    }
                    if (shift == 1 && ascii_char == 'f' && explorer_opened == 1) {
                        createdFiles = 0;
                        for (int i = 5000; i < 5011; i++) {
                            write("", i);
                        }
                        sectors = 5000; 
                        open_explorer();
                    }
                    if (ascii_char == '1' && shift == 1 && cursor_speed_counter > 1 && panel_opened == 1) {
                        mouse_speed++;
                        cursor_speed_counter--;
                        control_panel();
                    }
                    if (ascii_char == '2' && shift == 1 && cursor_speed_counter < 4 && panel_opened == 1) {
                        mouse_speed--;
                        cursor_speed_counter++;
                        control_panel();
                    }
                    if (ascii_char == '3' && shift == 1 && panel_opened == 1) {
                        scr = 0;
                        control_panel();
                    }
                    if (ascii_char == '4' && shift == 1 && panel_opened == 1) {
                        scr = 1;
                        control_panel();
                    }
                    if (ascii_char == '7' && panel_opened == 1 && shift == 1) {
                        sound = 1;
                        control_panel();
                    }
                    if (ascii_char == '8' && panel_opened == 1 && shift == 1) {
                        sound = 0;
                        control_panel();
                    }
                    if (ascii_char == 's' && panel_opened == 1 && shift == 1) {
                        show_snow = 1;
                        draw_window();
                        control_panel();
                    }
                    if (ascii_char == 'd' && panel_opened == 1 && shift == 1) {
                        show_snow = 0;
                        draw_window();
                        control_panel();
                    }
                    if (shift == 1 && panel_opened == 1 && ascii_char == 'g' && (system_delay - 1) >= 0) {
                        system_delay--;
                        control_panel();
                    }
                    if (shift == 1 && panel_opened == 1 && ascii_char == 'h' && (system_delay + 1) <= 10) {
                        system_delay++;
                        control_panel();
                    }
                    if (shift == 1 && panel_opened == 1 && ascii_char == 'w') {
                        pos_x = 0; pos_y = 0;
                        starfield = 1;
                        draw_window();
                        control_panel();
                    }
                    if (shift == 1 && panel_opened == 1 && ascii_char == 'e') {
                        pos_x = 0; pos_y = 0;
                        starfield = 0;
                        draw_window();
                        control_panel();
                    }
                    if (shift == 1 && panel_opened == 1 && ascii_char == 'n' && night_light == 0) {
                        pos_x = 0; pos_y = 0;
                        night_light = 1;
                        draw_window();
                        control_panel();
                    }
                    if (shift == 1 && panel_opened == 1 && ascii_char == 'b' && night_light == 1) {
                        pos_x = 0; pos_y = 0;
                        night_light = 0;
                        draw_window();
                        control_panel();
                    }
                    if (shift == 1 && panel_opened == 1 && ascii_char == 'k' && matrix_rain == 0) {
                        matrix_rain = 1;
                        control_panel();
                    }
                    if (shift == 1 && panel_opened == 1 && ascii_char == 'l' && matrix_rain == 1) {
                        matrix_rain = 0;
                        draw_window();
                        control_panel();
                    }
                    if (pos_x <= 110 && pos_y <= 40 && menuOpened == 0 && drag == 0 && ascii_char == 'e') {
                        exp_select = 0;
                        draw_window();
                        open_explorer();
                    }
                    if (pos_x <= 110 && pos_y <= 40 && menuOpened == 0 && drag == 0) {
                        if (exp_select == 0) {
                            prev_cursor();
                            for (int y = 0; y < 40; y++) {
                                for (int x = 0; x < 110; x++) {
                                    if (((x + y) & 1) == 0) {
                                        gfx_memory[y * x_render + x] = 0x5AEB;
                                    }
                                }
                            }
                            draw_expbtn(25, 432);
                            draw_cursor(pos_x, pos_y);
                            exp_select = 1;
                        }
                    }
                    else if (exp_select == 1) {
                        draw_window();
                        exp_select = 0;
                    }
                }
            }
        }
        update_screen();
        sleep(system_delay);
    }
}
int score = 0;
void draw_pong_pad(int px, int py, int erase) {
    for (int y = 0; y < pad_h; y++) {
        int sy = py + y;
        unsigned short bg = (sy < win2_y + 203) ? 0x0841 : ((sy < win2_y + 380) ? 0x10A2 : 0x1925);
        for (int x = 0; x < pad_w; x++) {
            int sx = px + x;
            if (erase == 1) {
                gfx_memory[sy * x_render + sx] = bg;
            }
            else {
                if (y == 0 || y == pad_h - 1 || x == 0 || x == pad_w - 1) {
                    gfx_memory[sy * x_render + sx] = 0xFF9E;
                }
                else if (y < 6) {
                    gfx_memory[sy * x_render + sx] = 0xFA20;
                }
                else if (y < 14) {
                    gfx_memory[sy * x_render + sx] = 0xD800;
                }
                else {
                    gfx_memory[sy * x_render + sx] = 0x7800;
                }
            }
        }
    }
}
void draw_pong_ball(int bx, int by, int erase) {
    for (int y = 0; y < ball_size; y++) {
        int sy = by + y;
        unsigned short bg = (sy < win2_y + 203) ? 0x0841 : ((sy < win2_y + 380) ? 0x10A2 : 0x1925);
        for (int x = 0; x < ball_size; x++) {
            int sx = bx + x;
            if ((x == 0 || x == ball_size - 1) && (y == 0 || y == ball_size - 1)) {
                continue;
            }
            if (erase == 1) {
                gfx_memory[sy * x_render + sx] = bg;
            }
            else {
                if (x >= 2 && x <= 3 && y >= 2 && y <= 3) {
                    gfx_memory[sy * x_render + sx] = 0xFFFF;
                }
                else if (y > 5 || x > 5) {
                    gfx_memory[sy * x_render + sx] = 0x0192;
                }
                else {
                    gfx_memory[sy * x_render + sx] = 0x07FF;
                }
            }
        }
    }
}

void update_matrix() {
    char word[5] = {'M', 'A', 'X', 'O', 'S'};
    if (mat_inited == 0) {
        unsigned int seed = 0x1337C0DE;
        for (int i = 0; i < 80; i++) {
            seed = seed * 1103515245 + 12345;
            mat_y[i] = ((int)((seed >> 16) % 65)) * 10;
            seed = seed * 1103515245 + 12345;
            mat_speed[i] = (int)((seed >> 16) % 5);
        }
        mat_inited = 1;
    }
    mat_tick++;
    if (mat_tick < 40) {
        return;
    }
    mat_tick = 0;
    for (int i = 0; i < 80; i++) {
        int sx = i * 16 + 4;
        int tail_y = mat_y[i] - 50;
        if (tail_y < 0) {
            tail_y += 660;
        }
        if (tail_y >= 0 && tail_y < 660) {
            if (!(sx < 115 && tail_y < 45)) {
                for (int dy = 0; dy < 8; dy++) {
                    unsigned short bg = get_bg_color(tail_y + dy);
                    for (int dx = 0; dx < 8; dx++) {
                        gfx_memory[(tail_y + dy) * x_render + (sx + dx)] = bg;
                    }
                }
            }
        }
        int prev_y = mat_y[i];
        int prev_idx = ((prev_y / 10) + mat_speed[i]) % 5;
        if (prev_y >= 0 && prev_y < 660) {
            if (!(sx < 115 && prev_y < 45)) {
                for (int dy = 0; dy < 8; dy++) {
                    unsigned short bg = get_bg_color(prev_y + dy);
                    for (int dx = 0; dx < 8; dx++) {
                        gfx_memory[(prev_y + dy) * x_render + (sx + dx)] = bg;
                    }
                }
                draw_char(word[prev_idx], sx, prev_y, 0x07E0);
            }
        }
        mat_y[i] += 10;
        if (mat_y[i] >= 660) {
            mat_y[i] = 0;
        }
        int cur_y = mat_y[i];
        int cur_idx = ((cur_y / 10) + mat_speed[i]) % 5;
        if (cur_y >= 0 && cur_y < 660) {
            if (!(sx < 115 && cur_y < 45)) {
                draw_char(word[cur_idx], sx, cur_y, 0xFFFF);
            }
        }
    }
}

void copy_file(int sec) {
    if (disk_exists == 0 || sec < 5000 || sec >= sectors || createdFiles >= 10) {
        return;
    }
    char copy_buf[512] = {0};
    read(sec, copy_buf);
    write(copy_buf, sectors);
    sectors++;
    createdFiles++;
}

void pong() {
        drag = 1;
        pong_opened = 1;
        pad_x = 140 + (140 / 2) - (pad_w / 2);
        pad_y = 150 + 550 - 40;
        ball_x = 140 + (600 / 2);
        ball_y = 150 + 100;
        collisions = 0;
        ball_dx = 3;
        ball_dy = 3;
        score = 0;
        render_win();
        int swin_x = 160;
        int swin_y = 172;
        draw_pong_pad(pad_x, pad_y, 0);
        draw_pong_ball(ball_x, ball_y, 0);
        print_string("Pong game - score: 0", 168, 183, 0x0000);
        print_string("Pong game - score: 0", 167, 182, 0xFFFF);
        update_screen();
        while (1) {
            unsigned char status = inb(0x64);
            if (status & 0x01) {
                if (status & 0x20) {
                    inb(0x60);
                    continue;
                }
            
            unsigned char scan_code = inb(0x60);
            if (scan_code < 0x80 && w_mode == 0) {
                char ascii_char = scan_code_to_ascii(scan_code);
                if (ascii_char == 'E') {
                    drag = 0;
                    pong_opened = 0;
                    draw_window();
                    break;
                }
                if (ascii_char == 'd' && pad_x <= 1020) {
                    draw_pong_pad(pad_x, pad_y, 1);
                    pad_x += 30;
                    draw_pong_pad(pad_x, pad_y, 0);
                    sleep(12);
                    update_screen();
                }
                if (ascii_char == 'a' && pad_x >= 190) {
                    draw_pong_pad(pad_x, pad_y, 1);
                    pad_x -= 30;
                    draw_pong_pad(pad_x, pad_y, 0);
                    sleep(12);
                    update_screen();
                }
            }
            }
            draw_pong_ball(ball_x, ball_y, 1);
            ball_x += ball_dx;
            ball_y += ball_dy;
            if (ball_x < 170) {
                ball_x = swin_x + 10;
                ball_dx = -ball_dx;
                no_sound();
            }
            if (ball_x > 1090) {
                ball_x = 1090;
                ball_dx = -ball_dx;
                no_sound();
            }
            if (ball_y < swin_y + 30) {
                ball_y = swin_y + 30;
                ball_dy = -ball_dy;
                no_sound();
            }
            if (ball_y + ball_size >= pad_y && ball_y <= pad_y + pad_h) {
                if (ball_x + ball_size >= pad_x && ball_x <= pad_x + pad_w) {
                    ball_y = pad_y - ball_size;
                    ball_dy = -ball_dy;
                    no_sound();
                    collisions++;
                    score++;
                    char str_score[10];
                    int_str(score, str_score);
                    draw_window();
                    render_win();
                    print_string("Pong game - score:", 168, 183, 0x0000);
                    print_string("Pong game - score:", 167, 182, 0xFFFF);
                    print_string(str_score, 281, 183, 0x0000);
                    print_string(str_score, 280, 182, 0xFFFF);
                    if (collisions == 5) {
                        collisions = 0;
                        ball_dx -= 1;
                        ball_dy -= 1;
                    }
                }
            }
            if (ball_y > pad_y) {
                pad_x = 500;
                pad_y = 580;
                pad_w = 60;
                pad_h = 20;
                ball_x = 500;
                ball_y = 360;
                drag = 0;
                collisions = 0;
                pong_opened = 0;
                score = 0;
                ball_dx = 3;
                ball_dy = 3;
                draw_window();
                no_sound();
                break;
            }
            draw_pong_ball(ball_x, ball_y, 0);
            sleep(12);
            update_screen();
        }
}

int star_tick = 0;
void update_starfield() {
    if (stars_inited == 0) {
        unsigned int seed = 0x5A17C0DE;
        for (int i = 0; i < 120; i++) {
            seed = seed * 1103515245 + 12345;
            star_x[i] = (int)((seed >> 16) % 1280) - 640;
            seed = seed * 1103515245 + 12345;
            star_y[i] = (int)((seed >> 16) % 720) - 360;
            seed = seed * 1103515245 + 12345;
            star_z[i] = ((seed >> 16) % 250) + 10;
        }
        stars_inited = 1;
    }
    star_tick++;
    if (star_tick < 6) {
        return;
    }
    star_tick = 0;
    for (int i = 0; i < 120; i++) {
        int old_sx = 640 + (star_x[i] * 128) / star_z[i];
        int old_sy = 360 + (star_y[i] * 128) / star_z[i];
        if (old_sx >= 0 && old_sx < 1280 && old_sy >= 0 && old_sy < 668) {
            if (!(old_sx < 115 && old_sy < 45)) {
                unsigned short bg = get_bg_color(old_sy);
                gfx_memory[old_sy * x_render + old_sx] = bg;
                if (old_sx + 1 < 1280) gfx_memory[old_sy * x_render + (old_sx + 1)] = bg;
                if (old_sy + 1 < 668) gfx_memory[(old_sy + 1) * x_render + old_sx] = get_bg_color(old_sy + 1);
                if (old_sx + 1 < 1280 && old_sy + 1 < 668) gfx_memory[(old_sy + 1) * x_render + (old_sx + 1)] = get_bg_color(old_sy + 1);
            }
        }
        star_z[i] -= 1;
        if (star_z[i] <= 4) {
            star_z[i] = 255;
        }
        int sx = 640 + (star_x[i] * 128) / star_z[i];
        int sy = 360 + (star_y[i] * 128) / star_z[i];
        if (sx >= 0 && sx < 1280 && sy >= 0 && sy < 668) {
            if (!(sx < 115 && sy < 45)) {
                unsigned short col = (star_z[i] < 90) ? 0xFFFF : ((star_z[i] < 170) ? 0xCE79 : 0x7DEF);
                gfx_memory[sy * x_render + sx] = col;
                if (star_z[i] < 110) {
                    if (sx + 1 < 1280) gfx_memory[sy * x_render + (sx + 1)] = col;
                    if (sy + 1 < 668) gfx_memory[(sy + 1) * x_render + sx] = col;
                    if (sx + 1 < 1280 && sy + 1 < 668) gfx_memory[(sy + 1) * x_render + (sx + 1)] = col;
                }
            }
        }
    }
}

void os_start(unsigned long multiboot_info_address, unsigned long magic) {
    raw_min2 = read_rtc_register(0x02);
    ready_min = bcd_to_binary(raw_min2);
    currentMin = ready_min;
    struct multiboot_info* mbi = (struct  multiboot_info*) multiboot_info_address;
    real_framebuffer = (unsigned short*)(unsigned long)mbi->framebuffer_addr;
    _gfx_memory_backend = back_buffer;
    if (mbi->framebuffer_pitch > 0) { REAL_PITCH = mbi->framebuffer_pitch; }
    if (mbi->framebuffer_bpp > 0) { REAL_BPP = mbi->framebuffer_bpp; }
    unsigned short width = mbi->framebuffer_width;
    unsigned short height = mbi->framebuffer_height;
    ram_mb = ((mbi->mem_upper + 1023) / 1024) + 1;
    if (mbi->flags & (1 << 9)) {
        bootloader = (char*)(unsigned long)mbi->boot_loader_name;
    }
    if (mbi->flags & (1 << 10)) {
        apm_supp = 1;
    }
    if ((mbi->flags & (1 << 3)) && mbi->mods_count > 0) {
        struct multiboot_mod_list* mods = (struct multiboot_mod_list*)(unsigned long)mbi->mods_addr;
        if (mbi->mods_count >= 1) { demo_elf_addr = (char*)(unsigned long)mods[0].mod_start; }
        if (mbi->mods_count >= 2) { doom_elf_addr = (char*)(unsigned long)mods[1].mod_start; }
        if (mbi->mods_count >= 3) {
            doom_wad_addr = (unsigned char*)(unsigned long)mods[2].mod_start;
            doom_wad_size = mods[2].mod_end - mods[2].mod_start;
        }
    }
    for (int y = 0; y < y_render; y++) {
        for (int x = 0; x < x_render; x++) {
            gfx_memory[y * x_render + x] = 0x0000;
        }
    }
    print_string("=======maxOS Boot Menu=======", 10, 15, 0xFFFF);
    print_string("Graphics initialized! 1280x720x16 mode working!", 10, 30, 0xFFFF);
    print_string("Press [1] to scan disk (may cause issues)", 10, 45, 0xFFFF);
    print_string("Press [2] to skip disk scan (without ATA driver)", 10, 60, 0xFFFF);
    print_string("Press [D] to disable start and off screen", 10, 75, 0xFFFF);
    print_string("Press [E] to enable start and off screen", 10, 90, 0xFFFF);
    update_screen();
    int choice = 0;
    while (1) {
        unsigned char status = inb(0x64);
        if (status & 0x01) {
            unsigned char scan_code = inb(0x60);
            if (scan_code < 0x80) {
                char ascii_char = scan_code_to_ascii(scan_code);
                if (ascii_char == '1') {
                    print_string("Disk scan is starting...", 10, 105, 0xFFFF);
                    choice = 1;
                    break;
                }
                if (ascii_char == '2') {
                    print_string("Disk scan skiped!", 10, 105, 0xFFFF);
                    choice = 0;
                    break;
                }
                if (ascii_char == 'd' && was_so_d == 0) {
                    so_screen = 0;
                    was_so_d = 1;
                    was_so_e = 0;
                    print_string("Startup and off screens disabled", 274, 75, 0xFFFF);
                    print_string("Startup and off screens enabled", 268, 90, 0x0000);
                    update_screen();
                }
                if (ascii_char == 'e' && was_so_e == 0) {
                    so_screen = 1;
                    was_so_e = 1;
                    was_so_d = 0;
                    print_string("Startup and off screens enabled", 268, 90, 0xFFFF);
                    print_string("Startup and off screens disabled", 274, 75, 0x0000);
                    update_screen();
                }
            }
        }
    }
    sleep(100);
    update_screen();
    unsigned char ide_status = inb(0x1F7);
    if (choice == 1) {
    if (ide_status != 0xFF && ide_status != 0x00 && ide_status != 0x7F) {
        for (int i = 0; i < 11; i++) {
            int checkSector = 4999 + i;
            char fileText[77];
            read(checkSector, fileText);
            if (fileText[0] != '\0') {
                sectors++;
                createdFiles++;
            }
        }
        sleep(100);
        print_string("Disk drive has been scanned and found!", 10, 120, 0xFFFF);
        update_screen();
    }
    else {
        disk_exists = 0;
        sectors = 5000;
        sleep(100);
        print_string("Disk drive doesn't found!", 10, 120, 0xFFFF);
        update_screen();
    }
    }
    else {
        disk_exists = 0;
        sectors = 5000;
        sleep(100);
        print_string("Disk scan skiped by user. maxFS2 disabled.", 10, 120, 0xFFFF);
        update_screen();
    }
    init_mouse();
    sleep(100);
    print_string("Mouse initializing complete!", 10, 135, 0xFFFF);
    update_screen();
    sleep(1300);
    if (so_screen == 1) {
    for (int y = 0; y < y_render; y++) {
        int row_offset = (y << 10) + (y << 8);
        for (int x = 0; x < x_render; x++) {
            unsigned short row_color3 = rgb565(2 + (y / 90), 8 + (y / 24), 14 + (y / 42));
            gfx_memory[row_offset + x] = row_color3;
        }
    }
    for (int y = 0; y < y_render; y++) {
        for (int x = 0; x < x_render; x++) {
            if (((x + y) & 1) == 0) { gfx_memory[y * x_render + x] = 0x1000; }
            else { continue; }
        }
    }
    for (int y = 0; y < y_render; y++) {
        for (int x = 0; x < x_render; x++) {
            if (y == 385 || y == 405) {
                gfx_memory[y * x_render + x] = 0xFF9E;
            }
            if (y >= 386 && y < 392) {
                if (((x + y) & 1) == 0) gfx_memory[y * x_render + x] = 0x5AEB;
                else continue;
            }
            else if (y >= 392 && y <= 404) {
                if (((x + y) & 1) == 0) gfx_memory[y * x_render + x] = 0x10A2;
                else continue;
            }
        }
    }
    print_string("maxOS is starting up...", 579, 421, 0x0000);
    print_string("maxOS is starting up...", 578, 420, 0xFF9E);
    print_string("By MaximTechnik3525", 11, 16, 0x0000);
    print_string("By MaximTechnik3525", 10, 15, 0xFFFF);
    update_screen();
    sleep(700);
    }
    char rp[11];
    read(5012, rp);
    if (rp[0] != '\0') {
        login_screen();
    }
    get_cpu(cpu_name);
    int_str(ram_mb, ram);
    char res_th[16];
    if (disk_exists == 1) {
        write("ATA driver and maxFS3 OK!", 5011);
        read(5011, fs_msg);
        read(5015, res_th);
    }
    if (str_cmp(res_th, "1")) { theme = 1; }
    else if (str_cmp(res_th, "2")) { theme = 2; }
    else if (str_cmp(res_th, "3")) { theme = 3; }
    else if (str_cmp(res_th, "4")) { theme = 4; }
    else if (str_cmp(res_th, "5")) { theme = 5; }
    else if (str_cmp(res_th, "6")) { theme = 6; }
    else if (str_cmp(res_th, "7")) { theme = 7; }
    else if (str_cmp(res_th, "8")) { theme = 8; }
    else if (str_cmp(res_th, "9")) { theme = 9; }
    else if (str_cmp(res_th, "10")) { theme = 10; }
    else if (str_cmp(res_th, "11")) { theme = 11; }
    else if (str_cmp(res_th, "12")) { theme = 12; }
    else if (str_cmp(res_th, "13")) { theme = 13; }
    else if (str_cmp(res_th, "14")) { theme = 14; }
    else if (str_cmp(res_th, "15")) { theme = 15; }
    else if (str_cmp(res_th, "16")) { theme = 16; }
    else if (str_cmp(res_th, "17")) { theme = 17; }
    else if (str_cmp(res_th, "18")) { theme = 18; }
    else if (str_cmp(res_th, "19")) { theme = 19; }
    else if (str_cmp(res_th, "20")) { theme = 20; }
    else if (str_cmp(res_th, "21")) { theme = 21; }
    else if (str_cmp(res_th, "22")) { theme = 22; }
    else {
        unsigned int tsc_low = 0;
        __asm__ __volatile__("rdtsc" : "=a"(tsc_low) : : "edx");
        unsigned int sec_now = bcd_to_binary(read_rtc_register(0x00));
        theme = ((tsc_low ^ (sec_now * 7)) % 22) + 1;
    }
}

void kaleidoscope() {
    drag = 1;
    render_win();
    int cx = win2_x + win2_w / 2;
    int cy = win2_y + (win2_h + 15) / 2;
    for (int y = win2_y + 15; y < win2_y + win2_h - 1; y++) {
        for (int x = win2_x + 1; x < win2_x + win2_w - 1; x++) {
            gfx_memory[y * x_render + x] = 0x0841;
        }
    }
    print_string("Kaleidoscope: [C]-Clear, [Esc]-Exit", win2_x + 8, win2_y + 6, 0x0000);
    print_string("Kaleidoscope: [C]-Clear, [Esc]-Exit", win2_x + 7, win2_y + 5, 0xFFFF);
    update_screen();
    int hue = 0;
    while (1) {
        unsigned char st = inb(0x64);
        if (st & 0x01) {
            if (st & 0x20) {
                unsigned char p0 = inb(0x60);
                if (!(p0 & 0x08)) {
                    continue;
                }
                while (!(inb(0x64) & 0x01)); int dx = (char)inb(0x60);
                while (!(inb(0x64) & 0x01)); int dy = (char)inb(0x60);
                prev_cursor();
                pos_x += dx / 2; pos_y -= dy / 2;
                if (pos_x < 0) { pos_x = 0; }
                if (pos_x > 1268) { pos_x = 1268; }
                if (pos_y < 0) { pos_y = 0; }
                if (pos_y > 708) { pos_y = 708; }

                if (pos_x > win2_x + 4 && pos_x < win2_x + win2_w - 5 &&
                    pos_y > win2_y + 18 && pos_y < win2_y + win2_h - 3) {
                    int ox = pos_x - cx;
                    int oy = pos_y - cy;
                    int pts[4][2] = {{cx + ox, cy + oy}, {cx - ox, cy - oy}, {cx + ox, cy - oy}, {cx - ox, cy + oy}};

                    int phase = (hue / 2) % 96;
                    int p = phase % 32;
                    int r = 0, g = 0, b = 0;
                    if (phase < 32) { r = 31 - p; g = p * 2; b = 0; }
                    else if (phase < 64) { r = 0; g = (31 - p) * 2; b = p; }
                    else { r = p; g = 0; b = 31 - p; }
                    unsigned short col = rgb565(r, g, b);
                    hue++;

                    for (int i = 0; i < 4; i++) {
                        for (int py = -1; py <= 1; py++) {
                            for (int px = -1; px <= 1; px++) {
                                gfx_memory[(pts[i][1] + py) * x_render + (pts[i][0] + px)] = col;
                            }
                        }
                    }
                }
                draw_cursor(pos_x, pos_y);
                update_screen();
            }
            else {
                unsigned char sc = inb(0x60);
                if (sc == 0xAA || sc == 0xB6) { shift = 0; }
                char ch = scan_code_to_ascii(sc);
                if (ch == 'E') {
                    shift = 0;
                    drag = 0;
                    draw_window();
                    break;
                }
                if (ch == 'c') {
                    prev_cursor();
    for (int y = win2_y + 15; y < win2_y + win2_h - 1; y++) {
        for (int x = win2_x + 1; x < win2_x + win2_w - 1; x++) {
            gfx_memory[y * x_render + x] = 0x0841;
        }
    }
                    draw_cursor(pos_x, pos_y);
                    update_screen();
                }
            }
        }
    }
}

int parse_number(char** stream) {
    int num = 0;
    while (**stream >= '0' && **stream <= '9') {
        num = num * 10 + (**stream - '0');
        (*stream)++;
    }
    if (**stream == '#') {
        (*stream)++;
    }
    return num;
}
int user_x = 0;
int user_y = 0;
int was_screen = 0;
int load_elf(char* file_buffer) {
    Elf32_Ehdr* ehdr = (Elf32_Ehdr*)file_buffer;
    if (ehdr->e_ident[0] != 0x7F || ehdr->e_ident[1] != 'E' ||
        ehdr->e_ident[2] != 'L' || ehdr->e_ident[3] != 'F') {
            return 0;
    }
    if (ehdr->e_type != 2 || ehdr->e_machine != 3) { return -1; }
    Elf32_Phdr* phdr = (Elf32_Phdr*)((unsigned int)file_buffer + ehdr->e_phoff);
    for (int i = 0; i < ehdr->e_phnum; i++) {
        if (phdr[i].p_type == 1) {
            unsigned char* src = (unsigned char*)(file_buffer + phdr[i].p_offset);
            unsigned char* dest = (unsigned char*)phdr[i].p_vaddr;
            for (unsigned int j = 0; j < phdr[i].p_filesz; j++) {
                dest[j] = src[j];
            }
            for (unsigned int j = phdr[i].p_filesz; j < phdr[i].p_memsz; j++) {
                dest[j] = 0;
            }
        }
    }
    maxos_api_t api;
    api.back_buffer = back_buffer;
    api.screen_w = x_render;
    api.screen_h = y_render;
    api.update_screen = update_screen;
    api.print_string = print_string;
    api.sleep = sleep;
    api.play_sound = play_sound;
    api.no_sound = no_sound;
    api.inb = inb;
    api.outb = outb;
    api.wad_addr = doom_wad_addr;
    api.wad_size = doom_wad_size;
    void (*entry_point)(maxos_api_t*) = (void (*)(maxos_api_t*))(ehdr->e_entry);
    entry_point(&api);
    draw_window();
    update_screen();
    return 1;
}
void execute_commands(char* str) {
    user_x = 0; user_y = 0; was_screen = 0;
    int i = 0;
    int loops = 1;
    if (str_in(str, "for#0"))   { loops = 0; }
    if (str_in(str, "for#5"))   { loops = 5; }
    if (str_in(str, "for#25"))  { loops = 25; }
    if (str_in(str, "for#50"))  { loops = 50; }
    if (str_in(str, "for#75"))  { loops = 75; }
    if (str_in(str, "for#100")) { loops = 100; }
    if (str_in(str, "for#150")) { loops = 150; }
    for (int loop = 0; loop < loops; loop++) {
        i = 0;
    while (str[i] != '\0') {
        if (str[i] == 's' && str[i+1] == 'e' && str[i+2] == 't' && str[i+3] == 'x' && str[i+4] == '#') {
            char* arg_ptr = &str[i+5];
            int get_x = parse_number(&arg_ptr);
            if (get_x >= 0 && get_x < x_render) {
                user_x = get_x;
            }
            i = (int)(arg_ptr - str);
            continue;
        }
        else if (str[i] == '+' && str[i+1] == 'x' && str[i+2] == '#') {
            char* arg_ptr = &str[i+3];
            int get_x = parse_number(&arg_ptr);
            if (get_x >= 0 && (user_x + get_x) < x_render) {
                user_x += get_x;
            }
            i = (int)(arg_ptr - str);
            continue;
        }
        else if (str[i] == '-' && str[i+1] == 'x' && str[i+2] == '#') {
            char* arg_ptr = &str[i+3];
            int get_x = parse_number(&arg_ptr);
            if (user_x >= 0 && (user_x - get_x) >= 0) {
                user_x -= get_x;
            }
            i = (int)(arg_ptr - str);
            continue;
        }
        else if (str[i] == '-' && str[i+1] == 'y' && str[i+2] == '#') {
            char* arg_ptr = &str[i+3];
            int get_y = parse_number(&arg_ptr);
            if (user_y >= 0 && (user_y - get_y) >= 0) {
                user_y -= get_y;
            }
            i = (int)(arg_ptr - str);
            continue;
        }
        else if (str[i] == '+' && str[i+1] == 'y' && str[i+2] == '#') {
            char* arg_ptr = &str[i+3];
            int get_y = parse_number(&arg_ptr);
            if (get_y >= 0 && (user_y + get_y) < y_render) {
                user_y += get_y;
            }
            i = (int)(arg_ptr - str);
            continue;
        }
        else if (str[i] == 's' && str[i+1] == 'e' && str[i+2] == 't' && str[i+3] == 'y' && str[i+4] == '#') {
            char* arg_ptr = &str[i+5];
            int get_y = parse_number(&arg_ptr);
            if (get_y >= 0 && get_y < 728) {
                user_y = get_y;
            }
            i = (int)(arg_ptr - str);
            continue;
        }
        else if (str[i] == 's' && str[i+1] == 'l' && str[i+2] == 'e' && str[i+3] == 'e' && str[i+4] == 'p' && str[i+5] == '#') {
            char* arg_ptr = &str[i += 6];
            int ms = parse_number(&arg_ptr);
            if (ms > 0) { sleep(ms); }
            i = (int)(arg_ptr - str);
            continue;
        }
        else if (str[i] == 'r' && str[i+1] == 'e' && str[i+2] == 'd' && str[i+3] == 'r') {
            i += 4;
            draw_window();
            continue;
        }
        else if (str[i] == 'b' && str[i+1] == 'e' && str[i+2] == 'e' && str[i+3] == 'p' && str[i+4] == '#') {
            char* arg_ptr = &str[i+5];
            int freq = parse_number(&arg_ptr);
            int ms = parse_number(&arg_ptr);
            if (freq > 0 && ms > 0) {
                play_sound(freq); sleep(ms); no_sound(); sleep(20);
            }
            i = (int)(arg_ptr - str);
            continue;
        }
        else if (str[i] == 's' && str[i+1] == 'c' && str[i+2] == 'o' && str[i+3] == 'i' && str[i+4] == 'n') {
            i += 5;
            play_sound(988); sleep(80); play_sound(1318); sleep(220); no_sound();
            continue;
        }
        else if (str[i] == 's' && str[i+1] == 'q' && str[i+2] == '#') {
            char* arg_ptr = &str[i+3];
            int custom_x = parse_number(&arg_ptr);
            int custom_y = parse_number(&arg_ptr);
            int custom_w = parse_number(&arg_ptr);
            int custom_h = parse_number(&arg_ptr);
            if (custom_x < 0 || custom_x > 960) custom_x = 0;
            if (custom_y < 0 || custom_y > 728) custom_y = 0;
            for (int y = custom_y; y < custom_y + custom_h; y++) {
                for (int x = custom_x; x < custom_x + custom_w; x++) {
                    if (custom_h + y < y_render) {
                        gfx_memory[y * x_render + x] = 0x0000;
                    }
                }
            }
            i = (int)(arg_ptr - str);
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == 'q' && str[i+3] == '#' && str[i+4] == 'x' && str[i+5] == '#' && str[i+6] == 'y') {
            i += 7;
            for (int y = 0; y < 40; y++) {
                for (int x = 0; x < 40; x++) {
                    int screen_x = user_x + x;
                    int screen_y = user_y + y;
                    gfx_memory[screen_y * x_render + screen_x] = 0x0000;
                }
            }
        }
        else if (str[i] == 'o' && str[i+1] == 'u' && str[i+2] == 't' && str[i+3] == 't' && str[i+4] == '#') {
            char* arg_ptr = &str[i + 5];
            int text_x = win2_x + 10;
            int text_y = win2_y + 23;
            while (*arg_ptr != ' ' && *arg_ptr != '\0' && *arg_ptr != '\n' && *arg_ptr != '\r') {
                draw_char(*arg_ptr, text_x, text_y, 0x0000);
                text_x += 6;
                arg_ptr++;
            }
            i = (int)(arg_ptr - str);
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '3') {
            i += 3;
            theme = 3;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '4') {
            i += 3;
            theme = 4;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '5') {
            i += 3;
            theme = 5;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '6') {
            i += 3;
            theme = 6;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '7') {
            i += 3;
            theme = 7;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '8') {
            i += 3;
            theme = 8;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '9') {
            i += 3;
            theme = 9;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '1' && str[i+3] == '0') {
            i += 4;
            theme = 10;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '1' && str[i+3] == '1') {
            i += 4;
            theme = 11;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '1' && str[i+3] == '2') {
            i += 4;
            theme = 12;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '1' && str[i+3] == '3') {
            i += 4;
            theme = 13;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '1' && str[i+3] == '4') {
            i += 4;
            theme = 14;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '1' && str[i+3] == '5') {
            i += 4;
            theme = 15;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '1' && str[i+3] == '6') {
            i += 4;
            theme = 16;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '1' && str[i+3] == '7') {
            i += 4;
            theme = 17;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '1' && str[i+3] == '8') {
            i += 4;
            theme = 18;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '1' && str[i+3] == '9') {
            i += 4;
            theme = 19;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '2' && str[i+3] == '0') {
            i += 4;
            theme = 20;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '2' && str[i+3] == '1') {
            i += 4;
            theme = 21;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '2' && str[i+3] == '2') {
            i += 4;
            theme = 22;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '1') {
            i += 3;
            theme = 1;
            draw_window();
            continue;
        }
        else if (str[i] == 'c' && str[i+1] == 's' && str[i+2] == '2') {
            i += 3;
            theme = 2;
            draw_window();
            continue;
        }
        else if (str[i] == 's' && str[i+1] == 't' && str[i+2] == 'b') {
            i += 3;
            drag = 1;
            continue;
        }
        else if (str[i] == 's' && str[i+1] == 't' && str[i+2] == 'f') {
            i += 3;
            drag = 0;
            continue;
        }
        else if (str[i] == 's' && str[i+1] == 't' && str[i+2] == 'c') {
            i += 3;
            drag = 2;
            continue;
        }
        else if (str[i] == 'e' && str[i+1] == 'r' && str[i+2] == 'r') {
            i += 3;
            error("Caused by user programm. Code: 0x03");
            continue;
        }
        else if (str[i] == 's' && str[i+1] == 'h' && str[i+2] == 't') {
            i += 3;
            shutdown();
            continue;
        }
        else if (str[i] == 'r' && str[i+1] == 'b' && str[i+2] == 't') {
            i += 3;
            reboot();
            continue;
        }
        else if (str[i] == 't' && str[i+1] == 'o' && str[i+2] == 'n') {
            i += 3;
            tail = 1;
            continue;
        }
        else if (str[i] == 't' && str[i+1] == 'o' && str[i+2] == 'f') {
            i += 3;
            tail = 0;
            continue;
        }
        else if (str[i] == 'f' && str[i+1] == 'm' && str[i+2] == 'a' && str[i+3] == 't') {
            i += 4;
            createdFiles = 0;
            for (int i = 5000; i < 5011; i++) {
                write("", i);
            }
            sectors = 5000;
            continue;
        }
        else if (str[i] == 'w' && str[i+1] == 'i' && str[i+2] == 'n') {
            i += 3;
            app_opened = 1;
            render_win();
        }
        else if (str[i] == 'f' && str[i+1] == 's' && str[i+2] == 'c' && str[i+3] == 'r' && str[i+4] == '#') {
            char* arg_ptr = &str[i+5];
            int x_w = parse_number(&arg_ptr);
            int y_w = parse_number(&arg_ptr);
            if (loop == 0) {
            if (x_w > 0 && y_w > 0) {
                for (int y = 0; y < y_w; y++) {
                    for (int x = 0; x < x_w; x++) {
                        gfx_memory[y * x_render + x] = 0xF77D;
                    }
                }
            }
            }
            i = (int)(arg_ptr - str);
            continue;
        }
        else if (str[i] == 'u' && str[i+1] == 'p' && str[i+2] == 'd') {
            i += 3;
            update_screen();
        }
        else if (str[i] == 'r' && str[i+1] == 'n' && str[i+2] == 'd' && str[i+3] == 'x') {
            i += 4;
            static unsigned int rnd = 1;
            rnd = rnd * 1103515245 + 12345;
            user_x = (rnd >> 16) % 1200;
        }
        else if (str[i] == 'r' && str[i+1] == 'n' && str[i+2] == 'd' && str[i+3] == 'y') {
            i += 4;
            static unsigned int rnd_y = 777;
            rnd_y = rnd_y * 1103515245 + 12345;
            user_y = (rnd_y >> 16) % 650;
        }
        else if (str[i] == 'w' && str[i+1] == 'a' && str[i+2] == 'i' && str[i+3] == 't' && str[i+4] == 'k') {
            i += 5;
            update_screen();
            while (1) {
                unsigned char st = inb(0x64);
                if (st & 0x01) {
                    if (st & 0x20) {
                        inb(0x60);
                        continue;
                    }
                    unsigned char sc = inb(0x60);
                    if (sc < 0x80) {
                        break;
                    }
                }
            }
        }
        else if (str[i] == '\n' || str[i] == '\r') {
            i++;
        }
        else {
            i++;
        }
    }
}
}
char len_str[10];

void render_win() {
	if (glitch == 0 && drag != 0) {
		int end_y = win2_y + win2_h;
		int end_x = win2_x + win2_w;
		if (notepad_opened == 0) {
			for (int y = win2_y + 5; y < end_y + 5; y++) {
				for (int x = win2_x + 5; x < end_x + 5; x++) {
					if (((x + y) & 1) == 0 && x < x_render && y < 695) {
						gfx_memory[y * x_render + x] = 0x0841;
					}
				}
			}
			for (int y = win2_y; y < end_y; y++) {
				for (int x = win2_x; x < end_x; x++) {
					if ((y > win2_y + 410 && y < win2_y + 425) && (x > win2_x + 280 && x < win2_x + 430) && explorer_opened == 1) {
						continue;
					}
					if (y == win2_y || x == win2_x || x == end_x - 1 || y == end_y - 1) {
						gfx_memory[y * x_render + x] = 0xC618;
						continue;
					}
					if (y < win2_y + 8) {
						if (((x + y) & 1) == 0) { gfx_memory[y * x_render + x] = 0x5AEB; }
						else { continue; }
					}
					else if (y < win2_y + 15) {
						if (((x + y) & 1) == 0) { gfx_memory[y * x_render + x] = 0x10A2; }
						else { continue; }
					}
					else if (y < win2_y + 43 && explorer_opened == 1) {
						gfx_memory[y * x_render + x] = 0x7BEF;
					}
					else if (pong_opened == 1) {
						if (y < win2_y + 203) { gfx_memory[y * x_render + x] = 0x0841; }
						else if (y < win2_y + 380) { gfx_memory[y * x_render + x] = 0x10A2; }
						else if (y < end_y - 1) { gfx_memory[y * x_render + x] = 0x1925; }
						else { gfx_memory[y * x_render + x] = 0x0000; }
					}
					else if (synth_opened == 1) {
						if (y < win2_y + 203) { gfx_memory[y * x_render + x] = 0xA388; }
						else if (y >= win2_y + 203 && y < win2_y + 403) { gfx_memory[y * x_render + x] = 0x82A5; }
						else { gfx_memory[y * x_render + x] = 0x5182; }
					}
					else {
						if (y < win2_y + 203) { gfx_memory[y * x_render + x] = 0xFF9E; }
						else if (y < end_y - 1) { gfx_memory[y * x_render + x] = 0xF77D; }
						else { gfx_memory[y * x_render + x] = 0x0000; }
					}
				}
			}
		}
		if (help_opened == 1) {
			print_string("Help", win2_x + 8, win2_y + 6, 0x0000);
			print_string("Help", win2_x + 7, win2_y + 5, 0xFFFF);
			print_string("Mouse or arrows to move cursor.", win2_x + 10, win2_y + 23, 0x0000);
			print_string("Esc to redraw desktop and close windows.", win2_x + 10, win2_y + 38, 0x0000);
			print_string("E or LMB to click.", win2_x + 10, win2_y + 53, 0x0000);
			print_string("F1 to save and run, F2 to save and exit, F3 to preview file in notepad.", win2_x + 10, win2_y + 68, 0x0000);
			print_string("Shift + L to open lock screen.", win2_x + 10, win2_y + 83, 0x0000);
			print_string("You can move windows with cursor on window's title.", win2_x + 10, win2_y + 98, 0x0000);
		}
		else if (info_opened == 1) {
			print_string("Hardware information. Press Esc to close.", win2_x + 8, win2_y + 6, 0x0000);
			print_string("Hardware information. Press Esc to close.", win2_x + 7, win2_y + 5, 0xFFFF);
			print_string("Your CPU:", win2_x + 10, win2_y + 23, 0x0000);
			print_string(cpu_name, win2_x + 70, win2_y + 23, 0x0000);
			print_string("Total RAM (MB):", win2_x + 10, win2_y + 38, 0x0000);
			print_string(ram, win2_x + 106, win2_y + 38, 0x0000);
			print_string("Bootloader:", win2_x + 10, win2_y + 53, 0x0000);
			print_string(bootloader, win2_x + 82, win2_y + 53, 0x0000);
			print_string("APM support:", win2_x + 10, win2_y + 68, 0x0000);
			if (apm_supp == 1) {
				print_string("OK", win2_x + 88, win2_y + 68, 0x0320);
			}
			else {
				print_string("No", win2_x + 88, win2_y + 68, 0x9000);
			}
			print_string("Disk:", win2_x + 10, win2_y + 83, 0x0000);
			if (fs_msg[0] != '\0' && disk_exists == 1) {
				print_string(fs_msg, win2_x + 46, win2_y + 83, 0x0320);
			}
			else {
				print_string("Disk for read and write not found!", win2_x + 46, win2_y + 83, 0x9000);
			}
			print_string("OS: maxOS 4.3 build 171248", win2_x + 10, win2_y + 98, 0x0000);
			int up_m = uptime_sec / 60;
			int up_s = uptime_sec % 60;
			char up_m_str[10];
			char up_s_str[10];
			int_str(up_m, up_m_str);
			int_str(up_s, up_s_str);
			print_string("Current session time:", win2_x + 10, win2_y + 113, 0x0000);
			print_string(up_m_str, win2_x + 142, win2_y + 113, 0x0000);
			print_string("min,", win2_x + 166, win2_y + 113, 0x0000);
			print_string(up_s_str, win2_x + 196, win2_y + 113, 0x0000);
			print_string("sec", win2_x + 220, win2_y + 113, 0x0000);
			pci_scan(win2_x + 10, win2_y + 128);
		}
		else if (notepad_opened == 1) {
			for (int y = win2_y; y < end_y; y++) {
				unsigned short bg = get_bg_color(y);
				for (int x = win2_x; x < end_x; x++) {
					gfx_memory[y * x_render + x] = bg;
				}
			}
			for (int y = win2_y + 5; y < end_y + 5; y++) {
				for (int x = win2_x + 5; x < end_x + 5; x++) {
					if (((x + y) & 1) == 0 && x < x_render && y < 695) {
						gfx_memory[y * x_render + x] = 0x0841;
					}
				}
			}
			for (int y = win2_y; y < end_y; y++) {
				for (int x = win2_x; x < end_x; x++) {
					if (y == win2_y || x == win2_x || x == end_x - 1 || y == end_y - 1) {
						gfx_memory[y * x_render + x] = 0xC618;
						continue;
					}
					if (y < win2_y + 8) {
						if (((x + y) & 1) == 0) { gfx_memory[y * x_render + x] = 0x5AEB; }
						else { continue; }
					}
					else if (y < win2_y + 15) {
						if (((x + y) & 1) == 0) { gfx_memory[y * x_render + x] = 0x10A2; }
						else { continue; }
					}
					else if (y < win2_y + 203) { gfx_memory[y * x_render + x] = 0xFF9E; }
					else if (y < end_y - 1) { gfx_memory[y * x_render + x] = 0xF77D; }
					else { gfx_memory[y * x_render + x] = 0x0000; }
				}
			}
			print_string("[F1] - Save and run, [F2] - Save and exit, [F3] - Preview file, [ESC] - Exit without saving", win2_x + 10, win2_y + 463, 0x0000);
			print_string("Shift + [F1-F5] - Change text color, Shift + [BACKSPACE] - Clear all", win2_x + 10, win2_y + 478, 0x0000);
			print_string("To create an app, start with '#app#'", win2_x + 10, win2_y + 493, 0x0000);
			int_str(textid, len_str);
			print_string(len_str, 1041, 183, 0x0000);
			print_string(len_str, 1040, 182, 0xFFFF);
			print_string("/ 509 b", 1066, 183, 0x0000);
			print_string("/ 509 b", 1065, 182, 0xFFFF);
		}
		else if (explorer_opened == 1) {
			print_string("Explorer: Shift+[F]-Format, [1-0]-Open, Shift+[1-0]-Delete, Ctrl+[1-0]-Copy, [Esc]-Close", win2_x + 8, win2_y + 6, 0x0000);
			print_string("Explorer: Shift+[F]-Format, [1-0]-Open, Shift+[1-0]-Delete, Ctrl+[1-0]-Copy, [Esc]-Close", win2_x + 7, win2_y + 5, 0xFFFF);
			print_string("File:", win2_x + 20, win2_y + 29, 0x0000);
			print_string("ID / Sector:", win2_x + 280, win2_y + 29, 0x0000);
			print_string("Size:", win2_x + 566, win2_y + 29, 0x0000);
			print_string("Type:", win2_x + 701, win2_y + 29, 0x0000);
			print_string("File:", win2_x + 19, win2_y + 28, 0xFFFF);
			print_string("ID / Sector:", win2_x + 279, win2_y + 28, 0xFFFF);
			print_string("Size:", win2_x + 565, win2_y + 28, 0xFFFF);
			print_string("Type:", win2_x + 700, win2_y + 28, 0xFFFF);
		}
		else if (power_opened == 1) {
			print_string("Power control", win2_x + 8, win2_y + 6, 0x0000);
			print_string("Power control", win2_x + 7, win2_y + 5, 0xFFFF);
			print_string("Press 1 to off pc.", win2_x + 10, win2_y + 23, 0x0000);
			print_string("Press 2 to reboot pc.", win2_x + 10, win2_y + 38, 0x0000);
			print_string("This will delete all unsaved data!", win2_x + 10, win2_y + 53, 0x9000);
			print_string("Press Esc to close this window.", win2_x + 10, win2_y + 68, 0x0000);
		}
		else if (panel_opened == 1) {
			char theme_id[10];
			int_str(theme, theme_id);
			char cursor_speed_str[10];
			int_str(cursor_speed_counter, cursor_speed_str);
			print_string("Control panel", win2_x + 8, win2_y + 6, 0x0000);
			print_string("Control panel", win2_x + 7, win2_y + 5, 0xFFFF);
			print_string("Color scheme (shift + -/+):", win2_x + 10, win2_y + 23, 0x0000);
			print_string(theme_id, win2_x + 179, win2_y + 23, 0x0000);
			print_string("Cursor speed (shift  +  1/2):", win2_x + 10, win2_y + 38, 0x0000);
			print_string(cursor_speed_str, win2_x + 191, win2_y + 38, 0x0000);
			print_string("Screensaver (shift + 3/4):", win2_x + 10, win2_y + 53, 0x0000);
			print_string("System sound (shift + 7/8):", win2_x + 10, win2_y + 83, 0x0000);
			if (sound == 1) {
				print_string("On", win2_x + 179, win2_y + 83, 0x0320);
			}
			else {
				print_string("Off", win2_x + 179, win2_y + 83, 0x9000);
			}
			if (scr == 1) { print_string("On", win2_x + 173, win2_y + 53, 0x0320); }
			if (scr == 0) { print_string("Off", win2_x + 173, win2_y + 53, 0x9000); }
			print_string("Cursor trail (shift + 5/6):", win2_x + 10, win2_y + 68, 0x0000);
			if (tail == 1) { print_string("On", win2_x + 179, win2_y + 68, 0x0320); }
			if (tail == 0) { print_string("Off", win2_x + 179, win2_y + 68, 0x9000); }
			print_string("Show snow on desktop (shift + S/D):", win2_x + 10, win2_y + 98, 0x0000);
			if (show_snow == 0) {
				print_string("Off", win2_x + 227, win2_y + 98, 0x9000);
			}
			else if (show_snow == 1) {
				print_string("On", win2_x + 227, win2_y + 98, 0x0320);
			}
			print_string("System update delay (shift + G/H):", win2_x + 10, win2_y + 113, 0x0000);
			char sd_str[16];
			int_str(system_delay, sd_str);
			print_string(sd_str, win2_x + 221, win2_y + 113, 0x0000);
			print_string("Animated stars (shift + W/E):", win2_x + 10, win2_y + 128, 0x0000);
			if (starfield == 1) {
				print_string("On", win2_x + 190, win2_y + 128, 0x0320);
			}
			else if (starfield == 0) {
				print_string("Off", win2_x + 190, win2_y + 128, 0x9000);
			}
            print_string("Night light (shift + N/B):", win2_x + 10, win2_y + 143, 0x0000);
            if (night_light == 1) {
                print_string("On", win2_x + 172, win2_y + 143, 0x0320);
            }
            else if (night_light == 0) {
                print_string("Off", win2_x + 172, win2_y + 143, 0x9000);
            }
            print_string("Animated matrix (shift + K/L):", win2_x + 10, win2_y + 158, 0x0000);
            if (matrix_rain == 1) {
                print_string("On", win2_x + 196, win2_y + 158, 0x0320);
            }
            else if (matrix_rain == 0) {
                print_string("Off", win2_x + 196, win2_y + 158, 0x9000);
            }
			print_string("Press shift + M to open ELF demo app.", win2_x + 10, win2_y + 173, 0x0000);
		}
		else if (open1 == 1) {
			print_string("Text file", win2_x + 8, win2_y + 6, 0x0000);
			print_string("Text file", win2_x + 7, win2_y + 5, 0xFFFF);
			print_string(file_output, win2_x + 10, win2_y + 23, text_col);
			print_string("Press Esc to close this window.", win2_x + 10, win2_y + 487, 0x0000);
		}
		else if (open2 == 1) {
			print_string("Text file preview", win2_x + 8, win2_y + 6, 0x0000);
			print_string("Text file preview", win2_x + 7, win2_y + 5, 0xFFFF);
			print_string(ftext, win2_x + 10, win2_y + 23, text_col);
			print_string("Press Esc to close this window.", win2_x + 10, win2_y + 487, 0x0000);
		}
		else if (open3 == 1) {
			print_string("No file", win2_x + 8, win2_y + 6, 0x0000);
			print_string("No file", win2_x + 7, win2_y + 5, 0xFFFF);
			print_string("File not found or empty!", win2_x + 10, win2_y + 23, 0x0000);
			print_string("Press Esc to close this window.", win2_x + 10, win2_y + 487, 0x0000);
		}
		else if (app_opened == 1) {
			print_string("Application", win2_x + 8, win2_y + 6, 0x0000);
			print_string("Application", win2_x + 7, win2_y + 5, 0xFFFF);
		}
		else if (synth_opened == 1) {
			print_string("Synthesizer", win2_x + 8, win2_y + 6, 0x0000);
			print_string("Synthesizer", win2_x + 7, win2_y + 5, 0xFFFF);
			for (int y = win2_y + 24; y < win2_y + 76; y++) {
				for (int x = win2_x + 120; x < win2_x + win2_w - 120; x++) {
					if (y == win2_y + 24 || y == win2_y + 75 || x == win2_x + 120 || x == win2_x + win2_w - 121) {
						gfx_memory[y * x_render + x] = 0x07FF;
					}
					else {
						gfx_memory[y * x_render + x] = 0x0841;
					}
				}
			}
			for (int y = win2_y + 28; y < win2_y + 72; y += 4) {
				for (int x = win2_x + 25; x < win2_x + 100; x += 4) {
					gfx_memory[y * x_render + x] = 0x5182;
					gfx_memory[y * x_render + (win2_x + win2_w - 125 + (x - win2_x))] = 0x5182;
				}
			}
			if (sound == 0) {
				print_string("WARNING: system sound is off! Enable it in the control panel.", win2_x + 135, win2_y + 45, 0xF800);
			}
			else {
				print_string("KEYS [1 - 0] to play notes (Hold to sustain)", win2_x + 135, win2_y + 34, 0x07FF);
				print_string("FX: [A, S, D, F, G, H]", win2_x + 135, win2_y + 54, 0x87E0);
			}
			int kb_x = win2_x + 33;
			int kb_y = win2_y + 95;
			for (int y = kb_y - 4; y < kb_y + 224; y++) {
				for (int x = kb_x - 4; x < kb_x + 904; x++) {
					gfx_memory[y * x_render + x] = 0x5182;
				}
			}
			char* key_nums[10] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "0"};
			for (int i = 0; i < 10; i++) {
				int kx = kb_x + i * 90;
				for (int y = kb_y; y < kb_y + 220; y++) {
					unsigned short col = (y > kb_y + 205) ? 0xCE79 : 0xFFFF;
					for (int x = kx; x < kx + 88; x++) {
						gfx_memory[y * x_render + x] = col;
					}
				}
				print_string(key_nums[i], kx + 41, kb_y + 190, 0x0000);
			}
			int black_pos[7] = {0, 1, 3, 4, 5, 7, 8};
			for (int i = 0; i < 7; i++) {
				int bx = kb_x + black_pos[i] * 90 + 64;
				for (int y = kb_y; y < kb_y + 130; y++) {
					for (int x = bx; x < bx + 50; x++) {
						if (x == bx || x == bx + 49 || y == kb_y + 129) {
							gfx_memory[y * x_render + x] = 0x4A49;
						}
						else {
							gfx_memory[y * x_render + x] = 0x0000;
						}
					}
				}
			}
		}
		else if (scan_opened == 1) {
			print_string("Disk Benchmark", win2_x + 8, win2_y + 6, 0x0000);
			print_string("Disk Benchmark", win2_x + 7, win2_y + 5, 0xFFFF);
			if (was_scan == 1) {
				print_string("Disk scanned already! Press Esc to close.", win2_x + 10, win2_y + 23, 0x0000);
			}
			else if (disk_exists == 0) {
				print_string("Disk not found! Press ESC to close this window", win2_x + 10, win2_y + 23, 0x9000);
			}
		}
	}   
}

void open_file(int sector) 
{
    drag = 1;
    explorer_opened = 0;
    if (disk_exists == 1 && sector != 1) { read(sector, file_output); }
    if (file_output[0] != '\0' && sector != 1) {
    if (str_in(file_output, "#app#")) 
    {
        execute_commands(file_output);
    }
    else
    {
        open1 = 1;
        render_win();
    }
    }
    else if (sector == 1) {
        if (str_in(ftext, "#app#")) {
            execute_commands(ftext);
        }
        else {
            open2 = 1;
            render_win();
        }
    }
    else {
        open3 = 1;
        render_win();
    }
}
int str_cmp(char* str1, char* str2) {
    int i = 0;
    while(str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) {
            return 0;
        }
        i++;
    }
    if (str1[i] != str2[i]) { return 0; }
    return 1;
}
int shift_p = 0;
void disk_marker() {
    if (busy == 0) {
        for (int y = 0; y < y_render; y++) {
            for (int x = 0; x < x_render; x++) {
                if ((x > 1100 && x < 1108) && y > 695 && y != 719 && ((x + y) & 1) == 0) {
                    gfx_memory[y * x_render + x] = 0x03EA;
                }
            }
        }
    }
    else if (busy == 1) {
        for (int y = 0; y < y_render; y++) {
            for (int x = 0; x < x_render; x++) {
                if ((x > 1100 && x < 1108) && y > 695 && y != 719 && ((x + y) & 1) == 0) {
                    gfx_memory[y * x_render + x] = 0x9000;
                }
            }
        }
    }
}
void write(char* msg, int sector) {
    if (disk_exists == 1) {
        unsigned short write_buffer[256] = {0};
        char* msg_ptr = (char*)write_buffer;
        int msg_id = 0;
        while (msg[msg_id] != '\0' && msg_id < 510) {
            msg_ptr[msg_id] = msg[msg_id];
            msg_id++;
        }
        msg_ptr[msg_id] = '\0';
        ata_write_sector(sector, write_buffer);
        busy = 1;
        disk_marker();
        update_screen();
        sleep(50);
        busy = 0;
        disk_marker();
        update_screen();
    }
}
void read(int sector, char* output) {
    if (disk_exists == 1) {
        unsigned short read_buffer[256] = {0};
        ata_read_sector(sector, read_buffer);
        char* disk_ptr = (char*)read_buffer;
        int i = 0;
        while (disk_ptr[i] != '\0' && i < 511) {
            output[i] = disk_ptr[i];
            i++;
        }
        output[i] = '\0';
        busy = 1;
        if (drag != 2) disk_marker();
        update_screen();
        sleep(50);
        busy = 0;
        if (drag != 2) disk_marker();
        update_screen();
    }
}
int enter_counter = 0;
int symbols_counter = 0;
void filew() {
    drag = 1;
    char str[512] = {0};
    if (disk_exists == 1) {
        read((sectors - 1), str);
    }
    w_mode = 1;
    notepad_opened = 1;
    render_win();
    if (str_cmp(ftext, str)) {
        if (str_in(ftext, "#app#")) {
            print_string("Notepad: scripting", 168, 183, 0x0000);
            print_string("Notepad: scripting", 167, 182, 0xFFFF);
        }
        else {
            print_string("Notepad: text file", 168, 183, 0x0000);
            print_string("Notepad: text file", 167, 182, 0xFFFF);
        }
    }
    else {
        if (str_in(ftext, "#app#")) {
            print_string("*Notepad: scripting", 168, 183, 0x0000);
            print_string("*Notepad: scripting", 167, 182, 0xFFFF);
        }
        else {
            print_string("*Notepad: text file", 168, 183, 0x0000);
            print_string("*Notepad: text file", 167, 182, 0xFFFF);
        }
    }
    print_string(ftext, 170, 200, text_col);
    update_screen();
    while (1) {
        unsigned char status = inb(0x64);
        if (status & 0x01) {
            if (status & 0x20) {
                inb(0x60);
                continue;
            }
            unsigned char scan_code = inb(0x60);
            if (scan_code == 0x2A || scan_code == 0x36) { shift_p = 1; }
            else if (scan_code == 0xAA || scan_code == 0xB6) { shift_p = 0; }
            if (scan_code < 0x80 && w_mode == 1 && drag != 2 && scan_code != 0x2A && scan_code != 0x36 && scan_code != 0xAA && scan_code != 0xB6) {
                char ascii_char = scan_code_to_ascii(scan_code);
                if (shift_p == 0 && ascii_char != 'E' && ascii_char != 'F' && ascii_char != 'B' && ascii_char != 'S' && ascii_char != 'U' && ascii_char != 'D' && ascii_char != 'L' && ascii_char != 'R' && ascii_char != 'T' && ascii_char != 'G' && ascii_char != 'C' && ascii_char != 'O' && ascii_char != 'M' && ascii_char != 'N') {
                    if (symbols_counter < 70 && textid < 509) {
                        ftext[textid] = ascii_char;
                        textid++;
                        ftext[textid] = '\0';
                        symbols_counter++;
                        render_win();
                        if (str_cmp(ftext, str)) {
                            if (str_in(ftext, "#app#")) {
                                print_string("Notepad: scripting", 168, 183, 0x0000);
                                print_string("Notepad: scripting", 167, 182, 0xFFFF);
                            }
                            else {
                                print_string("Notepad: text file", 168, 183, 0x0000);
                                print_string("Notepad: text file", 167, 182, 0xFFFF);
                            }
                        }
                        else {
                            if (str_in(ftext, "#app#")) {
                                print_string("*Notepad: scripting", 168, 183, 0x0000);
                                print_string("*Notepad: scripting", 167, 182, 0xFFFF);
                            }
                            else {
                                print_string("*Notepad: text file", 168, 183, 0x0000);
                                print_string("*Notepad: text file", 167, 182, 0xFFFF);
                            }
                        }
                        print_string(ftext, 170, 200, text_col);
                        update_screen();
                    }
                }
                else if (ascii_char == 'B') {
                    if (textid > 0) {
                        textid--;
                        if (ftext[textid] == '\n') {
                            enter_counter--;
                            int str_id = textid - 1;
                            symbols_counter = 0;
                            while (str_id >= 0 && ftext[str_id] != '\n') {
                                symbols_counter++;
                                str_id--;
                            }
                        }
                        else {
                            symbols_counter--;
                        }
                        ftext[textid] = '\0';
                        render_win();
                        if (str_cmp(ftext, str)) {
                            if (str_in(ftext, "#app#")) {
                                print_string("Notepad: scripting", 168, 183, 0x0000);
                                print_string("Notepad: scripting", 167, 182, 0xFFFF);
                            }
                            else {
                                print_string("Notepad: text file", 168, 183, 0x0000);
                                print_string("Notepad: text file", 167, 182, 0xFFFF);
                            }
                        }
                        else {
                            if (str_in(ftext, "#app#")) {
                                print_string("*Notepad: scripting", 168, 183, 0x0000);
                                print_string("*Notepad: scripting", 167, 182, 0xFFFF);
                            }
                            else {
                                print_string("*Notepad: text file", 168, 183, 0x0000);
                                print_string("*Notepad: text file", 167, 182, 0xFFFF);
                            }
                        }
                        print_string(ftext, 170, 200, text_col);
                        update_screen();
                    }
                }
                if (ascii_char == 'B' && shift_p == 1) {
                    textid = 0;
                    enter_counter = 0;
                    symbols_counter = 0;
                    ftext[0] = '\0';
                }
                if (shift_p == 1 && ascii_char != '00') {
                    if (symbols_counter < 70 && textid < 509) {
                        symbols_counter++;
                        if (ascii_char == '=') { ftext[textid] = '+'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == '1') { ftext[textid] = '!'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == '2') { ftext[textid] = '@'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == '3') { ftext[textid] = '#'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == '4') { ftext[textid] = '$'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == '5') { ftext[textid] = '%'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == '6') { ftext[textid] = '^'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == '7') { ftext[textid] = '&'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == '8') { ftext[textid] = '*'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == '9') { ftext[textid] = '('; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == '0') { ftext[textid] = ')'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'F') { text_col = 0x0000; print_string(ftext, 170, 200, text_col); }
                        if (ascii_char == 'S') { text_col = 0x0112; print_string(ftext, 170, 200, text_col); }
                        if (ascii_char == 'T') { text_col = 0x9000; print_string(ftext, 170, 200, text_col); }
                        if (ascii_char == 'G') { text_col = 0x9400; print_string(ftext, 170, 200, text_col); }
                        if (ascii_char == 'C') { text_col = 0x0320; print_string(ftext, 170, 200, text_col); }
                        if (ascii_char == 'q') { ftext[textid] = 'Q'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'w') { ftext[textid] = 'W'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'e') { ftext[textid] = 'E'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'r') { ftext[textid] = 'R'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 't') { ftext[textid] = 'T'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'y') { ftext[textid] = 'Y'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'u') { ftext[textid] = 'U'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'i') { ftext[textid] = 'I'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'o') { ftext[textid] = 'O'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'p') { ftext[textid] = 'P'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'a') { ftext[textid] = 'A'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 's') { ftext[textid] = 'S'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'd') { ftext[textid] = 'D'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'f') { ftext[textid] = 'F'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'g') { ftext[textid] = 'G'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'h') { ftext[textid] = 'H'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'j') { ftext[textid] = 'J'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'k') { ftext[textid] = 'K'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'l') { ftext[textid] = 'L'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'z') { ftext[textid] = 'Z'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'x') { ftext[textid] = 'X'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'c') { ftext[textid] = 'C'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'v') { ftext[textid] = 'V'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'b') { ftext[textid] = 'B'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'n') { ftext[textid] = 'N'; textid++; ftext[textid] = '\0'; }
                        if (ascii_char == 'm') { ftext[textid] = 'M'; textid++; ftext[textid] = '\0'; }
                        render_win();
                        if (str_cmp(ftext, str)) {
                            if (str_in(ftext, "#app#")) {
                                print_string("Notepad: scripting", 168, 183, 0x0000);
                                print_string("Notepad: scripting", 167, 182, 0xFFFF);
                            }
                            else {
                                print_string("Notepad: text file", 168, 183, 0x0000);
                                print_string("Notepad: text file", 167, 182, 0xFFFF);
                            }
                        }
                        else {
                            if (str_in(ftext, "#app#")) {
                                print_string("*Notepad: scripting", 168, 183, 0x0000);
                                print_string("*Notepad: scripting", 167, 182, 0xFFFF);
                            }
                            else {
                                print_string("*Notepad: text file", 168, 183, 0x0000);
                                print_string("*Notepad: text file", 167, 182, 0xFFFF);
                            }
                        }
                        print_string(ftext, 170, 200, text_col);
                        update_screen();
                    }
                }
                else if (shift_p == 0 && enter_counter < 24 && ascii_char == '\E') {
                    ftext[textid] = '\n';
                    textid++;
                    ftext[textid] = '\0';
                    enter_counter++;
                    symbols_counter = 0;
                    render_win();
                        if (str_cmp(ftext, str)) {
                            if (str_in(ftext, "#app#")) {
                                print_string("Notepad: scripting", 168, 183, 0x0000);
                                print_string("Notepad: scripting", 167, 182, 0xFFFF);
                            }
                            else {
                                print_string("Notepad: text file", 168, 183, 0x0000);
                                print_string("Notepad: text file", 167, 182, 0xFFFF);
                            }
                        }
                        else {
                            if (str_in(ftext, "#app#")) {
                                print_string("*Notepad: scripting", 168, 183, 0x0000);
                                print_string("*Notepad: scripting", 167, 182, 0xFFFF);
                            }
                            else {
                                print_string("*Notepad: text file", 168, 183, 0x0000);
                                print_string("*Notepad: text file", 167, 182, 0xFFFF);
                            }
                        }
                        print_string(ftext, 170, 200, text_col);
                        update_screen();
                }
                else if (ascii_char == 'F') {
                    if (createdFiles < 10 && disk_exists == 1) {
                        write(ftext, sectors);
                        w_mode = 0;
                        notepad_opened = 0;
                        draw_window();
                        open_file(sectors);
                        sectors++;
                        createdFiles++;
                        break;
                    }
                    else {
                        play_sound(100); sleep(60); no_sound();
                        sleep(60);
                        play_sound(100); sleep(60); no_sound();
                    }
                }
                else if (ascii_char == 'S') {
                    if (createdFiles < 10 && disk_exists == 1) {
                        write(ftext, sectors);
                        w_mode = 0;
                        notepad_opened = 0;
                        draw_window();
                        sectors++;
                        createdFiles++;
                        break;
                    }
                    else {
                        play_sound(100); sleep(60); no_sound();
                        sleep(60);
                        play_sound(100); sleep(60); no_sound();
                    }
                }
                else if (ascii_char == 'E') {
                    w_mode = 0;
                    notepad_opened = 0;
                    drag = 0;
                    draw_window();
                    break;
                }
                else if (ascii_char == 'T') {
                    w_mode = 0;
                    notepad_opened = 0;
                    draw_window();
                    open_file(1);
                    break;
                }
            }
        }
    }
}

void help() {
    help_opened = 1;
    drag = 1;
    render_win();
}

void control_panel() {
    drag = 1;
    panel_opened = 1;
    render_win();
}

void power() {
    drag = 1;
    power_opened = 1;
    render_win();
}

void draw_calc(char* expr, char* res) {
    render_win();
    print_string("Calculator:", win2_x + 8, win2_y + 6, 0x0000);
    print_string("Calculator:", win2_x + 7, win2_y + 5, 0xFFFF);
    print_string(expr, win2_x + 81, win2_y + 6, 0x0000);
    print_string(expr, win2_x + 80, win2_y + 5, 0xFFFF);
    for (int y = win2_y + 28; y < win2_y + 92; y++) {
        for (int x = win2_x + 20; x < win2_x + win2_w - 20; x++) {
            if (y == win2_y + 28 || y == win2_y + 91 || x == win2_x + 20 || x == win2_x + win2_w - 21) {
                gfx_memory[y * x_render + x] = 0x07FF;
            }
            else {
                gfx_memory[y * x_render + x] = 0x0841;
            }
        }
    }
    print_string("Expression:", win2_x + 30, win2_y + 40, 0xCE79);
    print_string(expr, win2_x + 105, win2_y + 40, 0xFFFF);
    print_string("Result:", win2_x + 30, win2_y + 66, 0x07E0);
    print_string(res, win2_x + 82, win2_y + 66, 0x07FF);
    print_string("[0-9] - Digits, [+ - * /] - Operators, [ENTER] - Calculate, [BACKSPACE] - Erase, [C] - Clear all, [ESC] - Exit", win2_x + 20, win2_y + 112, 0x0000);
    char* keys[4][4] = {
        {"7", "8", "9", "/"},
        {"4", "5", "6", "*"},
        {"1", "2", "3", "-"},
        {"C", "0", "=", "+"}
    };
    int pad_start_x = win2_x + 235;
    int pad_start_y = win2_y + 132;
    int btn_w = 115;
    int btn_h = 78;
    int gap = 12;
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            int bx = pad_start_x + c * (btn_w + gap);
            int by = pad_start_y + r * (btn_h + gap);
            unsigned short top_col = 0x5AEB;
            unsigned short mid_col = 0x2945;
            unsigned short bot_col = 0x18C3;
            if (c == 3 || (r == 3 && c == 2)) {
                top_col = 0x05BF;
                mid_col = 0x0276;
                bot_col = 0x0192;
            }
            else if (r == 3 && c == 0) {
                top_col = 0xD800;
                mid_col = 0x9000;
                bot_col = 0x5000;
            }
            for (int y = by; y < by + btn_h; y++) {
                for (int x = bx; x < bx + btn_w; x++) {
                    if (x == bx || y == by) {
                        gfx_memory[y * x_render + x] = 0xFF9E;
                    }
                    else if (y == by + btn_h - 1 || x == bx + btn_w - 1) {
                        gfx_memory[y * x_render + x] = 0x10A2;
                    }
                    else if (y < by + 22) {
                        gfx_memory[y * x_render + x] = top_col;
                    }
                    else if (y < by + 56) {
                        gfx_memory[y * x_render + x] = mid_col;
                    }
                    else {
                        gfx_memory[y * x_render + x] = bot_col;
                    }
                }
            }
            int tx = bx + (btn_w / 2) - 3;
            int ty = by + (btn_h / 2) - 4;
            print_string(keys[r][c], tx + 1, ty + 1, 0x0000);
            print_string(keys[r][c], tx, ty, 0xFFFF);
        }
    }
    update_screen();
}
void calc() {
    drag = 1;
    char expr[32] = {0};
    char res[32] = "0";
    int idx = 0;
    int sh = 0;
    draw_calc(expr, res);
    while (1) {
        unsigned char st = inb(0x64);
        if (st & 0x01) {
            if (st & 0x20) {
                inb(0x60);
                continue;
            }
            unsigned char sc = inb(0x60);
            if (sc == 0x2A || sc == 0x36) {
                sh = 1;
                continue;
            }
            if (sc == 0xAA || sc == 0xB6) {
                sh = 0;
                continue;
            }
            if (sc < 0x80) {
                char ch = scan_code_to_ascii(sc);
                if (ch == 'E') {
                    drag = 0;
                    draw_window();
                    break;
                }
                if (ch == 'B') {
                    if (idx > 0) {
                        idx--;
                        expr[idx] = '\0';
                        draw_calc(expr, res);
                    }
                }
                if (ch == 'c') {
                    idx = 0;
                    expr[0] = '\0';
                    res[0] = '0';
                    res[1] = '\0';
                    draw_calc(expr, res);
                }
                if (ch == '\E') {
                    int ans = 0; int i = 0; int neg_a = 0; int div_zero = 0;
                    if (expr[i] == '-') {
                        neg_a = 1;
                        i++;
                    }
                    while (expr[i] >= '0' && expr[i] <= '9') {
                        ans = ans * 10 + (expr[i] - '0');
                        i++;
                    }
                    if (neg_a) {
                        ans = -ans;
                    }

                    while (expr[i] != '\0') {
                        char op = expr[i];
                        if (op != '+' && op != '-' && op != '*' && op != '/') {
                            break;
                        }
                        i++;

                        int b = 0; int neg_b = 0;
                        if (expr[i] == '-') {
                            neg_b = 1;
                            i++;
                        }
                        while (expr[i] >= '0' && expr[i] <= '9') {
                            b = b * 10 + (expr[i] - '0');
                            i++;
                        }
                        if (neg_b) {
                            b = -b;
                        }

                        if (op == '+') { ans += b; }
                        else if (op == '-') { ans -= b; }
                        else if (op == '*') { ans *= b; }
                        else if (op == '/') {
                            if (b == 0) { div_zero = 1; break; }
                            ans /= b;
                        }
                    }

                    if (div_zero == 1) {
                        draw_calc(expr, "Error: Division by zero!");
                    }
                    else {
                        if (ans < 0) {
                            res[0] = '-';
                            int_str(-ans, &res[1]);
                        }
                        else {
                            int_str(ans, res);
                        }
                        draw_calc(expr, res);
                    }
                }
                else if (idx < 28) {
                    char add = 0;   
                    if (sh == 1 && ch == '=') {
                        add = '+';
                    }
                    else if (sh == 1 && ch == '8') {
                        add = '*';
                    }
                    else if (sh == 0 && ((ch >= '0' && ch <= '9') || ch == '-' || ch == '/')) {
                        add = ch;
                    }
                    if (add != 0) {
                        expr[idx++] = add;
                        expr[idx] = '\0';
                        draw_calc(expr, res);
                    }
                }
            }
        }
        sleep(5);
    }
}

const int sin_tab[64] = {
    0, 25, 50, 74, 98, 121, 142, 162, 180, 197, 212, 225, 236, 245, 251, 255,
    256, 255, 251, 245, 236, 225, 212, 197, 180, 162, 142, 121, 98, 74, 50, 25,
    0, -25, -50, -74, -98, -121, -142, -162, -180, -197, -212, -225, -236, -245, -251, -255,
    -256, -255, -251, -245, -236, -225, -212, -197, -180, -162, -142, -121, -98, -74, -50, -25
};
int fast_sin(int angle) { return sin_tab[angle & 63]; }
int fast_cos(int angle) { return sin_tab[(angle + 16) & 63]; }
unsigned short get_cube_color() {
    if (theme == 1)  return 0x0112;
    if (theme == 2)  return 0xC800;
    if (theme == 3)  return 0xB269;
    if (theme == 4)  return 0x3186;
    if (theme == 5)  return 0x032F;
    if (theme == 6)  return 0x0320;
    if (theme == 7)  return 0x90A8;
    if (theme == 8)  return 0xB300;
    if (theme == 9)  return 0x7800;
    if (theme == 10) return 0x10A2;
    if (theme == 11) return 0x0276;
    if (theme == 12) return 0x8010;
    if (theme == 13) return 0x0400;
    if (theme == 14) return 0x5812;
    if (theme == 15) return 0xA012;
    if (theme == 16) return 0x9000;
    if (theme == 17) return 0x036A;
    if (theme == 18) return 0xA180;
    if (theme == 19) return 0x0192;
    if (theme == 20) return 0x04B0;
    if (theme == 21) return 0xD800;
    if (theme == 22) return 0x07E0;
    return 0x0112;
}
void draw_line_3d(int x0, int y0, int x1, int y1, unsigned short color) {
    int dx = x1 > x0 ? x1 - x0 : x0 - x1;
    int sx = x0 < x1 ? 1 : -1;
    int dy = y1 > y0 ? y0 - y1 : y1 - y0;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    while (1) {
        if (x0 >= win2_x + 2 && x0 < win2_x + win2_w - 3 && y0 >= win2_y + 16 && y0 < win2_y + win2_h - 3) {
            gfx_memory[y0 * x_render + x0] = color;
            gfx_memory[y0 * x_render + (x0 + 1)] = color;
            gfx_memory[(y0 + 1) * x_render + x0] = color;
        }
        if (x0 == x1 && y0 == y1) { break; }
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}
void draw_3d_cube(int cx, int cy, int size, int angle_x, int angle_y, unsigned short color) {
    int vx[8] = {-1, 1, 1, -1, -1, 1, 1, -1};
    int vy[8] = {-1, -1, 1, 1, -1, -1, 1, 1};
    int vz[8] = {-1, -1, -1, -1, 1, 1, 1, 1};
    int px[8], py[8];
    int sx = fast_sin(angle_x), cx_a = fast_cos(angle_x);
    int sy = fast_sin(angle_y), cy_a = fast_cos(angle_y);
    for (int i = 0; i < 8; i++) {
        int x = vx[i] * size;
        int y = vy[i] * size;
        int z = vz[i] * size;
        int y1 = (y * cx_a - z * sx) >> 8;
        int z1 = (y * sx + z * cx_a) >> 8;
        int x2 = (x * cy_a + z1 * sy) >> 8;
        int z2 = (-x * sy + z1 * cy_a) >> 8;
        int fov = 320;
        int dist = fov + z2;
        if (dist < 50) { dist = 50; }
        px[i] = cx + (x2 * fov) / dist;
        py[i] = cy + (y1 * fov) / dist;
    }
    int edges[12][2] = {
        {0,1}, {1,2}, {2,3}, {3,0},
        {4,5}, {5,6}, {6,7}, {7,4},
        {0,4}, {1,5}, {2,6}, {3,7}
    };
    for (int i = 0; i < 12; i++) {
        draw_line_3d(px[edges[i][0]], py[edges[i][0]], px[edges[i][1]], py[edges[i][1]], color);
    }
}
void cube_app() {
    drag = 1;
    cube_opened = 1;
    int ax = 0;
    int ay = 0;
    int cube_size = 95;
    render_win();
    print_string("3D engine. W/S - zoom, ESC - exit", win2_x + 8, win2_y + 6, 0x0000);
    print_string("3D engine. W/S - zoom, ESC - exit", win2_x + 7, win2_y + 5, 0xFFFF);
    while (1) {
        unsigned char status = inb(0x64);
        if (status & 0x01) {
            if (status & 0x20) {
                inb(0x60);
                continue;
            }
            unsigned char scan_code = inb(0x60);
            if (scan_code < 0x80) {
                char ascii_char = scan_code_to_ascii(scan_code);
                if (ascii_char == 'E') {
                    drag = 0;
                    cube_opened = 0;
                    draw_window();
                    break;
                }
                else if (ascii_char == 'w' && cube_size < 160) { cube_size += 5; }
                else if (ascii_char == 's' && cube_size > 30) { cube_size -= 5; }
            }
        }
        for (int y = win2_y + 16; y < win2_y + win2_h - 2; y++) {
            unsigned short bg = (y < win2_y + 203) ? 0xFF9E : 0xFF7D;
            for (int x = win2_x + 2; x < win2_x + win2_w - 2; x++) {
                gfx_memory[y * x_render + x] = bg;
            }
        }
        draw_3d_cube(win2_x + (win2_w / 2), win2_y + (win2_h / 2) + 10, cube_size, ax, ay, get_cube_color());
        ax = (ax + 1) & 63;
        ay = (ay + 1) & 63;
        update_screen();
        sleep(16);
    }
}

unsigned int pci_read_config(unsigned char bus, unsigned char slot, unsigned char func, unsigned char offset);
void pci_write_config(unsigned char bus, unsigned char slot, unsigned char func, unsigned char offset, unsigned int value);
unsigned int inl(unsigned short port);
void outl(unsigned short port, unsigned int data);
unsigned short rtl_iobase = 0;
unsigned char mac_addr[6] = {0};
unsigned char router_mac[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
unsigned char rx_buffer[8192 + 16 + 1500] __attribute__((aligned(4)));
unsigned char tx_buffer[4][1536] __attribute__((aligned(4)));
int tx_cur = 0;
unsigned short rx_offset = 0;
int net_found = 0;
void net_app();
unsigned short htons(unsigned short v) { return (v << 8) | (v >> 8); }
unsigned short net_checksum(void* vdata, int length) {
    unsigned char* data = (unsigned char*)vdata;
    unsigned int acc = 0;
    for (int i = 0; i + 1 < length; i += 2) {
        unsigned short word = (data[i] << 8) | data[i + 1];
        acc += word;
    }
    if (length & 1) {
        acc += data[length - 1] << 8;
    }
    while (acc >> 16) {
        acc = (acc & 0xFFFF) + (acc >> 16);
    }
    return (unsigned short)(~acc);
}
void rtl8139_init() {
    net_found = 0;
    for (int bus = 0; bus < 8; bus++) {
        for (int slot = 0; slot < 32; slot++) {
            unsigned int id = pci_read_config(bus, slot, 0, 0);
            if ((id & 0xFFFF) == 0x10EC && ((id >> 16) & 0xFFFF) == 0x8139) {
                unsigned int bar0 = pci_read_config(bus, slot, 0, 0x10);
                rtl_iobase = bar0 & 0xFFFC;
                unsigned int cmd = pci_read_config(bus, slot, 0, 0x04);
                pci_write_config(bus, slot, 0, 0x04, cmd | 0x05);
                outb(rtl_iobase + 0x52, 0x00);
                outb(rtl_iobase + 0x37, 0x10);
                while ((inb(rtl_iobase + 0x37) & 0x10) != 0);
                outl(rtl_iobase + 0x30, (unsigned int)rx_buffer);
                outw(rtl_iobase + 0x3C, 0x0005);
                outl(rtl_iobase + 0x44, 0x0000000F | (1 << 7));
                outb(rtl_iobase + 0x37, 0x0C);
                for (int i = 0; i < 6; i++) {
                    mac_addr[i] = inb(rtl_iobase + i);
                }
                rx_offset = 0;
                tx_cur = 0;
                net_found = 1;
                return;
            }
        }
    }
}
void rtl8139_send(void* data, int len) {
    if (net_found == 0 || len > 1500) { return; }
    unsigned char* src = (unsigned char*)data;
    for (int i = 0; i < len; i++) { tx_buffer[tx_cur][i] = src[i]; }
    while (len < 60) { tx_buffer[tx_cur][len++] = 0; }
    outl(rtl_iobase + 0x20 + (tx_cur * 4), (unsigned int)tx_buffer[tx_cur]);
    outl(rtl_iobase + 0x10 + (tx_cur * 4), len);
    tx_cur = (tx_cur + 1) % 4;
}
void send_arp_request() {
    unsigned char pkt[42];
    for (int i = 0; i  < 6; i++) {
        pkt[i] = 0xFF;
        pkt[6 + i] = mac_addr[i];
    }
    pkt[12] = 0x08; pkt[13] = 0x06;
    pkt[14] = 0x00; pkt[15] = 0x01;
    pkt[16] = 0x08; pkt[17] = 0x00;
    pkt[18] = 6; pkt[19] = 4;
    pkt[20] = 0x00; pkt[21] = 0x01;
    for (int i = 0; i < 6; i++) {
        pkt[22 + i] = mac_addr[i]; pkt[32 + i] = 0x00;
    }
    pkt[28] = 10; pkt[29] = 0; pkt[30] = 2; pkt[31] = 15;
    pkt[38] = 10, pkt[39] = 0; pkt[40] = 2; pkt[41] = 2;
    rtl8139_send(pkt, 42);
}
void send_ping_gateway(unsigned short seq) {
    unsigned char pkt[74];
    for (int i = 0; i < 6; i++) {
        pkt[i] = router_mac[i];
        pkt[6 + i] = mac_addr[i];
    }
    pkt[12] = 0x08; pkt[13] = 0x00;
    unsigned char* ip = &pkt[14];
    ip[0] = 0x45; ip[1] = 0x00;
    ip[2] = 0x00; ip[3] = 60;
    ip[4] = 0x00; ip[5] = seq;
    ip[6] = 0x00; ip[7] = 0x00;
    ip[8] = 64; ip[9] = 1;
    ip[10] = 0; ip[11] = 0;
    ip[12] = 10; ip[13] = 0; ip[14] = 2; ip[15] = 15;
    ip[16] = 10; ip[17] = 0; ip[18] = 2; ip[19] = 2;
    unsigned short ip_cs = net_checksum(ip, 20);
    ip[10] = ip_cs >> 8; ip[11] = ip_cs & 0xFF;
    unsigned char* icmp = &pkt[34];
    icmp[0] = 8; icmp[1] = 0;
    icmp[2] = 0; icmp[3] = 0;
    icmp[4] = 0x12; icmp[5] = 0x34;
    icmp[6] = seq >> 8; icmp[7] = seq & 0xFF;
    for (int i = 0; i < 32; i++) {
        icmp[8 + i] = 'A' + (i % 26);
    }
    unsigned short icmp_cs = net_checksum(icmp, 40);
    icmp[2] = icmp_cs >> 8; icmp[3] = icmp_cs & 0xFF;
    rtl8139_send(pkt, 74);
}
unsigned char reply_ip[4] = {0};
unsigned char reply_ttl = 0;
unsigned short reply_seq = 0;
int poll_network(int* got_arp, int* got_pong) {
    if (net_found == 0) {
        return 0;
    }
    if ((inb(rtl_iobase + 0x37) & 0x01) != 0) {
        return 0;
    }
    unsigned short* hdr = (unsigned short*)(rx_buffer + rx_offset);
    unsigned short status = hdr[0];
    unsigned short len = hdr[1];
    unsigned char* pkt = rx_buffer + rx_offset + 4;
    if (status & 0x01) {
        unsigned short eth_type = (pkt[12] << 8 | pkt[13]);
        if (eth_type == 0x0806 && pkt[21] == 2) {
            for (int i = 0; i < 6; i++) {
                router_mac[i] = pkt[22 + i];
            }
            *got_arp = 1;
        }
        else if (eth_type == 0x0800 && pkt[23] == 1 && pkt[34] == 0) {
            reply_ip[0] = pkt[26];
            reply_ip[1] = pkt[27];
            reply_ip[2] = pkt[28];
            reply_ip[3] = pkt[29];
            reply_ttl = pkt[22];
            reply_seq = (pkt[40] << 8 | pkt[41]);
            *got_pong = 1;
        }
    }
    rx_offset = (rx_offset + len + 4 + 3) & ~3;
    if (rx_offset >= 8192) {
        rx_offset %= 8192;
    }
    outw(rtl_iobase + 0x38, rx_offset - 16);
    outw(rtl_iobase + 0x3E, 0x05);
    return 1;
}
void net_app() {
    drag = 1;
    net_opened = 1;
    if (net_found == 0) {
        rtl8139_init();
    }
    int got_arp = 0;
    int got_pong = 0;
    int ping_count = 0;
    int line_y = win2_y + 68;
    render_win();
    print_string("Network control. Please, do not spam with ping", win2_x + 8, win2_y + 6, 0x0000);
    print_string("Network control. Please, do not spam with ping", win2_x + 7, win2_y + 5, 0xFFFF);
    if (net_found == 0) {
        print_string("RTL8139 Network card not found! Check your PC or emulator", win2_x + 10, win2_y + 23, 0x0000);
    }
    else {
        print_string("NIC: Realtek RTL8139 - OK! | Local IP: 10.0.2.15 | Gateway: 10.0.2.2", win2_x + 10, win2_y + 38, 0x0000);
        print_string("Press [P] tp ping 10.0.2.2 (Google DNS), [ESC] to close this window.", win2_x + 10, win2_y + 53, 0x0000);
        send_arp_request();
    }
    update_screen();
    while (1) {
                if (got_arp == 1) {
                    got_arp = 0;
                    print_string("ARP resolved: Gateway 10.0.2.2 MAC found!", win2_x + 10, line_y, 0x0320);
                    line_y += 16;
                    if (line_y > win2_y + 475) {
                        line_y = win2_y + 75;
                    }
                    update_screen();
                }
        poll_network(&got_arp, &got_pong);
        if (got_pong == 1) {
            got_pong = 0;
            play_sound(900); sleep(50); no_sound();
            char ip0[4], ip1[4], ip2[4], ip3[4], ttl_s[6], seq_s[6];
            int_str(reply_ip[0], ip0);
            int_str(reply_ip[1], ip1);
            int_str(reply_ip[2], ip2);
            int_str(reply_ip[3], ip3);
            int_str(reply_ttl, ttl_s);
            int_str(reply_seq, seq_s);
            print_string("Reply from:", win2_x + 10, line_y, 0x0320);
            print_string(ip0, win2_x + 82, line_y, 0x0320);
            print_string(".", win2_x + 94, line_y, 0x0320);
            print_string(ip1, win2_x + 100, line_y, 0x0320);
            print_string(".", win2_x + 106, line_y, 0x0320);
            print_string(ip2, win2_x + 112, line_y, 0x0320);
            print_string(".", win2_x + 118, line_y, 0x0320);
            print_string(ip3, win2_x + 124, line_y, 0x0320);
            print_string("| bytes=32 | TTL=", win2_x + 140, line_y, 0x0320);
            print_string(ttl_s, win2_x + 243, line_y, 0x0320);
            print_string("| seq=", win2_x + 268, line_y, 0x0320);
            print_string(seq_s, win2_x + 306, line_y, 0x0320);
            line_y += 16;
            if (line_y > win2_y + 475) {
                line_y = win2_y + 75;
            }
            update_screen();
        }
        unsigned char status = inb(0x64);
        if (status & 0x01) {
        if (status & 0x20) {
            inb(0x60);
            continue;
        }
        unsigned char scan_code = inb(0x60);
        if (scan_code < 0x80) {
            char ascii_char = scan_code_to_ascii(scan_code);
            if (ascii_char == 'E') {
                drag = 0;
                net_opened = 0;
                draw_window();
                break;
            }
            if (ascii_char == 'p' && net_found == 1) {
                ping_count++;
                if (router_mac[0] == 0xFF) {
                    send_arp_request();
                    sleep(30);
                    poll_network(&got_arp, &got_pong);
                }
                print_string("Pinging 10.0.2.2 with 32 bytes of data...", win2_x + 10, line_y, 0x0000);
                line_y += 16;
                if (line_y > win2_y + 475) {
                    line_y = win2_y + 75;
                }
                send_ping_gateway(ping_count);
                sleep(50);
                update_screen();
            }
        }
    }
        sleep(10);
    }
}

void progressbar(char* file_des, int xend) {
        for (int y = win2_y + 412; y < win2_y + 423; y++) {
            for (int x = win2_x + 282; x < xend; x++) {
                if (((x + y) & 1) == 0) {
                    if (y == win2_y + 412) {
                        gfx_memory[y * x_render + x] = 0xFF9E;
                    }
                    else if (y < win2_y + 416) {
                        gfx_memory[y * x_render + x] = 0x5AEB;
                    }
                    else { gfx_memory[y * x_render + x] = 0x10A2; }
                }
            }
        }
        print_string(file_des, win2_x + 285, win2_y + 435, 0x0000);
}

void cpu_win() {
    info_opened = 1;
    drag = 1;
    render_win();
}

void disk_scanner() {
    drag = 1;
    scan_opened = 1;
    render_win();
    print_string("Disk Benchmark", win2_x + 8, win2_y + 6, 0x0000);
    print_string("Disk Benchmark", win2_x + 7, win2_y + 5, 0xFFFF);

    if (disk_exists == 0) {
        print_string("Disk not found! Press ESC to close this window", win2_x + 10, win2_y + 23, 0x9000);
        update_screen();
        return;
    }
    else {
        print_string("Scanning 160 sectors (4995 - 5154)...", win2_x + 10, win2_y + 23, 0x0000);
        print_string("Sectors: Green - good, Yellow - slow, Red - bad", win2_x + 10, win2_y + 38, 0x0000);

        int grid_x = win2_x + 20;
        int grid_y = win2_y + 68;
        int cols = 20;
        int rows = 8;
        int box_w = 42;
        int box_h = 26;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                int bx = grid_x + c * (box_w + 4);
                int by = grid_y + r * (box_h + 4);
                for (int y = by; y < by + box_h; y++) {
                    for (int x = bx; x < bx + box_w; x++) {
                        if (y == by || y == by + box_h - 1 || x == bx || x == bx + box_w - 1) {
                            gfx_memory[y * x_render + x] = 0x4A49;
                        }
                        else {
                            gfx_memory[y * x_render + x] = 0xAD55;
                        }
                    }
                }
            }
        }
        update_screen();

        unsigned short sector_buf[256];
        unsigned int total_cycles = 0;
        int good_cnt = 0;
        int slow_cnt = 0;
        int bad_cnt = 0;
        for (int i = 0; i < rows * cols; i++) {
            unsigned char st = inb(0x64);
            if (st & 0x01) {
                if (st & 0x20) {
                    inb(0x60);
                }
                else {
                    unsigned char sc = inb(0x60);
                    if (sc == 0x01) {
                        no_sound();
                        drag = 0;
                        scan_opened = 0;
                        was_scan = 0;
                        draw_window();
                        return;
                    }
                }
            }
            unsigned int t1 = 0, t2 = 0;
            __asm__ __volatile__("rdtsc" : "=a"(t1) : : "edx");
            ata_read_sector(4995 + i, sector_buf);
            __asm__ __volatile__("rdtsc" : "=a"(t2) : : "edx");
            unsigned int diff = (t2 >= t1) ? (t2 - t1) : 10000;
            total_cycles += (diff >> 10);
            unsigned short block_col = 0x07E0;
            unsigned char ata_err = inb(0x1F7);
            if (ata_err & 0x21) {
                block_col = 0xF800;
                bad_cnt++;
            }
            else if (diff > 1500000) {
                block_col = 0xFFE0;
                slow_cnt++;
            }
            else {
                good_cnt++;
            }
            int r = i / cols;
            int c = i % cols;
            int bx = grid_x + c * (box_w + 4);
            int by = grid_y + r * (box_h + 4);

            for (int y = by + 1; y < by + box_h - 1; y++) {
                for (int x = bx + 1; x < bx + box_w - 1; x++) {
                    gfx_memory[y * x_render + x] = block_col;
                }
            }

            if (i % 4 == 0) {
                play_sound(600 + (i * 3));
                update_screen();
                sleep(8);
                no_sound();
            }
        }

        char cycles_str[16], good_str[16], slow_str[16], bad_str[16];
        int_str((int)(total_cycles / 1000), cycles_str);
        int_str(good_cnt, good_str);
        int_str(slow_cnt, slow_str);
        int_str(bad_cnt, bad_str);

        int res_y = grid_y + rows * (box_h + 4) + 18;
        print_string("Benchmark complete! Read 80 KB (160 sectors).", win2_x + 20, res_y, 0x0320);
        print_string("CPU Cycles spent (K):", win2_x + 20, res_y + 18, 0x0000);
        print_string(cycles_str, win2_x + 152, res_y + 18, 0x0000);
        print_string("Fast sectors:", win2_x + 20, res_y + 36, 0x0000);
        print_string(good_str, win2_x + 104, res_y + 36, 0x0320);
        print_string("Slow sectors:", win2_x + 150, res_y + 36, 0x0000);
        print_string(slow_str, win2_x + 234, res_y + 36, 0x9400);
        print_string("Bad sectors:", win2_x + 280, res_y + 36, 0x0000);
        print_string(bad_str, win2_x + 358, res_y + 36, 0xF800);
        print_string("Press Esc to close.", win2_x + 20, res_y + 60, 0x0000);
        was_scan = 1;
        update_screen();
    }
}

void delete_file(int sec) {
    if (disk_exists == 0 || sec < 5000 || sec >= sectors) {
        return;
    }
    char temp_buf[512] = {0};
    for (int s = sec; s < sectors - 1; s++) {
        read(s + 1, temp_buf);
        write(temp_buf, s);
    }
    write("", sectors - 1);
    sectors--;
    createdFiles--;
}
void open_explorer() {
        drag = 1;
        explorer_opened = 1;
        render_win();
        int line = win2_y + 53;
        int file_id = 1;
        for (int i = 0; i < (sectors - 5000); i++) {
            char str[77];
            int currentFile = 5000 + i;
            read(currentFile, str);
            if (str[0] != '\0') {
                char fileName[21];
                for (int i = 0; i < 20; i++) {
                    fileName[i] = '\0';
                }
                for (int char_id = 0; char_id < 20; char_id++) {
                    if (str[char_id] == '\0') {
                        break;
                    }
                    fileName[char_id] = str[char_id];
                    fileName[20] = '\0';
                }
                print_string(fileName, win2_x + 10, line, 0x0000);
            }
            int real_size = 0;
            char real_size_str[16];
            char ss[512] = {0};
            read(currentFile, ss);
            for (int char_id = 0; char_id < 511; char_id++) {
                if (ss[char_id] == '\0') { break; }
                real_size++;
            }
            int_str(real_size, real_size_str);
            print_string(real_size_str, win2_x + 572, line, 0x0000);
            print_string("b", win2_x + 602, line, 0x0000);
            if (str_in(ss, "#app#")) {
                print_string("Script", win2_x + 700, line, 0x9000);
            }
            else {
                print_string("Text", win2_x + 700, line, 0x0320);
            }
            char file_id_str[509];
            char sector_str[10];
            int_str(file_id, file_id_str);
            int_str(currentFile, sector_str);
            print_string(file_id_str, win2_x + 290, line, 0x0000);
            print_string("/", win2_x + 300, line, 0x0000);
            print_string(sector_str, win2_x + 310, line, 0x0000);
            line += 15;
            file_id++;
        }
        if (createdFiles == 0) { progressbar("0/10 files storage used", win2_x + 285); }
        if (createdFiles == 1) { progressbar("1/10 files storage used", win2_x + 300); }
        if (createdFiles == 2) { progressbar("2/10 files storage used", win2_x + 315); }
        if (createdFiles == 3) { progressbar("3/10 files storage used", win2_x + 330); }
        if (createdFiles == 4) { progressbar("4/10 files storage used", win2_x + 345); }
        if (createdFiles == 5) { progressbar("5/10 files storage used", win2_x + 360); }
        if (createdFiles == 6) { progressbar("6/10 files storage used", win2_x + 375); }
        if (createdFiles == 7) { progressbar("7/10 files storage used", win2_x + 390); }
        if (createdFiles == 8) { progressbar("8/10 files storage used", win2_x + 405); }
        if (createdFiles == 9) { progressbar("9/10 files storage used", win2_x + 420); }
        if (createdFiles == 10) { progressbar("10/10 files storage used", win2_x + 428); }
}

void int_str(int num, char* str) {
    int i = 0;
    if (num == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return;
    }
    while (num > 0) {
        str[i++] = (num % 10) + '0';
        num /= 10;
    }
    str[i] = '\0';
    int len = i;
    for (int j = 0; j < len / 2; j++) {
        char temp = str[j];
        str[j] = str[len - 1 - j];
        str[len - 1 - j] = temp;
    }
}
void sleep(unsigned int ms) {
    for (unsigned int i = 0; i < ms; i++) {
        outb(0x43, 0x30);
        outb(0x40, 0xA9);
        outb(0x40, 0x04);
        unsigned char status = 0;
        while ((status & 0x80) == 0) {
            outb(0x43, 0xE2);
            status = inb(0x40);
        }
    }
}
void outw(unsigned short port, unsigned short val) { __asm__ volatile("outw %0, %1" : : "a"(val), "Nd"(port)); }
void shutdown() {
    drag = 2;
    if (so_screen == 1) {
    for (int y = 0; y < y_render; y++) {
        int row_offset = (y << 10) + (y << 8);
        for (int x = 0; x < x_render; x++) {
            unsigned short row_color2 = rgb565(12 + (y / 45), 1, 1);
            gfx_memory[row_offset + x] = row_color2;
        }
    }
    for (int y = 0; y < 720; y++) {
        for (int x = 0; x < 1280; x++) {
            if (((x + y) & 1) == 0) {
                gfx_memory[y * x_render + x] = 0x10A2;
            }
            else { continue; }
        }
    }
    for (int y = 0; y < 720; y++) {
        for (int x = 0; x < 1280; x++) {
            if (((x + y) & 1) == 0) {
                if (y >= 386 && y < 392) {
                gfx_memory[y * x_render + x] = 0xF800;
            }
            else if (y >= 392 && y <= 404) {
                gfx_memory[y * x_render + x] = 0x5000;
            }
            }
            if (y == 385 || y == 405) { gfx_memory[y * x_render + x] = 0xFF9E; }
        }
    }
    print_string("maxOS is shutting down...", 576, 421, 0x0000);
    print_string("maxOS is shutting down...", 575, 420, 0xF800);
    update_screen();
    sleep(700);
    }
    outw(0xB004, 0x2000);
    outw(0x604, 0x2000);
    outw(0x4004, 0x3400);
    outw(0x0B004, 0x2000);
    error("Power off ports are unavaivable! Code: 0x01");
    update_screen();
}
void reboot() {
    drag = 2;
    if (so_screen == 1) {
    for (int y = 0; y < y_render; y++) {
        int row_offset = (y << 10) + (y << 8);
        for (int x = 0; x < x_render; x++) {
            unsigned short row_color2 = rgb565(12 + (y / 45), 1, 1);
            gfx_memory[row_offset + x] = row_color2;
        }
    }
    for (int y = 0; y < 720; y++) {
        for (int x = 0; x < 1280; x++) {
            if (((x + y) & 1) == 0) {
                gfx_memory[y * x_render + x] = 0x10A2;
            }
            else { continue; }
        }
    }
    for (int y = 0; y < 720; y++) {
        for (int x = 0; x < 1280; x++) {
            if (((x + y) & 1) == 0) {
                if (y >= 386 && y < 392) {
                gfx_memory[y * x_render + x] = 0xF800;
            }
            else if (y >= 392 && y <= 404) {
                gfx_memory[y * x_render + x] = 0x5000;
            }
            }
            if (y == 385 || y == 405) { gfx_memory[y * x_render + x] = 0xFF9E; }
        }
    }
    print_string("maxOS is rebooting...", 581, 421, 0x0000);
    print_string("maxOS is rebooting...", 580, 420, 0xF800);
    update_screen();
    sleep(700);
    }
    outb(0x64, 0xFE);
    volatile unsigned long long idt_pointer = 0;
    __asm__ __volatile__("lidt %0" : : "m" (idt_pointer));
    __asm__ __volatile__("int $0");
    error("Reboot command is unavaivable! Code: 0x02");
    update_screen();
}
void error(char* err) {
    drag = 2;
    for (int y = 0; y < y_render; y++) {
        for (int x = 0; x < x_render; x++) {
            unsigned short row_color5 = rgb565(8 + (y / 55), 0, 2);
            gfx_memory[y * x_render + x] = row_color5;
        }
    }
    print_string("maxOS critical error!", 561, 11, 0x0000);
    print_string("maxOS critical error!", 560, 10, 0xFFFF);
    print_string(err, 11, 31, 0x0000);
    print_string(err, 10, 30, 0xFFFF);
    print_string("Your PC will be restarted in a few seconds...", 11, 51, 0x0000);
    print_string("Your PC will be restarted in a few seconds...", 10, 50, 0xFFFF);
    print_string("If this keep happening, try to fix the issues or avoid repeating this actions.", 11, 71, 0x0000);
    print_string("If this keep happening, try to fix the issues or avoid repeating this actions.", 10, 70, 0xFFFF);
    print_string("You can check error description and code, to get more information.", 11, 91, 0x0000);
    print_string("You can check error description and code, to get more information.", 10, 90, 0xFFFF);
    for (int y = 0; y < 24; y++) {
        for (int x = 0; x < 24; x++) {
            int screen_x = 1200 + x;
            int screen_y = 70 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = sad_smile_icon[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0xF800; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0x10A2; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0x5000; }
            }
        }
    }
    update_screen();
    //play_sound(100); sleep(400); no_sound(); sleep(100); play_sound(150); sleep(350); no_sound(100); sleep(100); play_sound(100); sleep(400); no_sound();
    sleep(4000); reboot();
}
int str_in(char* main_string, char* substring) {
    int i = 0;
    if (substring[0] == '\0') return 1;
    while (main_string[i] != '\0') {
        int j = 0;
        while (main_string[i + j] == substring[j] && substring[j] != '\0') { j++; }
        if (substring[j] == '\0') { return 1; }
        i++;
    }
    return 0;
}
void play_sound(unsigned int nfreq) {
    if (sound == 1) {
        unsigned int div;
        unsigned char tmp;
        div = 1193180 / nfreq;
        outb(0x43, 0xB6);
        outb(0x42, (unsigned char) (div & 0xFF));
        outb(0x42, (unsigned char) ((div >> 8) & 0xFF));
        tmp = inb(0x61);
        if (tmp != (tmp | 3)) {
            outb(0x61, tmp | 3);
        }
    }
}

void no_sound() {
    unsigned char tmp = inb(0x61) & 0xFC;
    outb(0x61, tmp);
}
void prev_cursor() {
    int prev_x = pos_x;
    int prev_y = pos_y;
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int erase_x = prev_x + x;
            int erase_y = prev_y + y;
            if (erase_x < x_render && erase_y < y_render && erase_x >= 0 && erase_y >= 0) {
                gfx_memory[erase_y * x_render + erase_x] = cursor_back[y][x];
            }
        }
    }
}
void outb(unsigned short port, unsigned char data) {__asm__ __volatile__("outb %0, %1" : : "a"(data), "Nd"(port));}
void wait_mouse(unsigned char type) {
    unsigned int timeout = 100000;
    if (type == 0) {
        while (timeout--) { if ((inb(0x64) & 2) == 0) return; }
    }
    else {
        while (timeout--) { if ((inb(0x64) & 1) == 1) return; }
    }
}
void init_mouse() {
    wait_mouse(0);
    outb(0x64, 0xA8);
    wait_mouse(0);
    outb(0x64, 0xD4);
    wait_mouse(0);
    outb(0x60, 0xF4);
    wait_mouse(1);
    inb(0x60);
    wait_mouse(0);
    outb(0x64, 0xD4);
    wait_mouse(0);
    outb(0x60, 0xE8);
    wait_mouse(1);
    inb(0x60);
    wait_mouse(0);
    outb(0x64, 0xD4);
    wait_mouse(0);
    outb(0x60, 0x00);
    wait_mouse(1);
    inb(0x60);
}

void get_cpu(char* buffer) {
    unsigned int registers[4];
    for (unsigned int i = 0; i < 3; i++) {
        unsigned int id = 0x80000002 + i;
        __asm__ __volatile__ ("cpuid" : "=a"(registers[0]), "=b"(registers[1]), "=c"(registers[2]), "=d"(registers[3]) : "a"(id));
    
        for (int reg = 0; reg < 4; reg++) {
            for (int byte = 0; byte < 4; byte++) {
                *buffer = (registers[reg] >> (byte * 8)) & 0xFF;
                buffer++;
            }
        }
    }
    *buffer = 0;
}
void draw_btn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 5 + x;
            int screen_y = 364 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = help_icon[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0x2417; }
                else if (pixel_type2 == 2 ) { gfx_memory[screen_y * x_render + screen_x] = 0xFFFF; }
                else if (pixel_type2 == 3 ) { gfx_memory[screen_y * x_render + screen_x] = 0x110F; }
                else if (pixel_type2 == 4 ) { gfx_memory[screen_y * x_render + screen_x] = 0x0000; }
            }
        }
    }
    print_string("Help", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("Help", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_cpubtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 5 + x;
            int screen_y = 384 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = arch_icon[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0x528A; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0x3186; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0x31A6; }
                else if (pixel_type2 == 4) { gfx_memory[screen_y * x_render + screen_x] = 0x10A2; }
            }
        }
    }
    print_string("Hardware information", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("Hardware information", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_filebtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 5 + x;
            int screen_y = 404 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = note_icon[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0xA4AC; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0xD612; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0xFFBB; }
                else if (pixel_type2 == 4) { gfx_memory[screen_y * x_render + screen_x] = 0xF737; }
            }
        }
    }
    print_string("Notepad", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("Notepad", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_expbtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 5 + x;
            int screen_y = 424 + y;
            if (menuOpened == 1) {
                screen_x = 5 + x;
                screen_y = 424 + y;
            }
            else {
                screen_x = 42 + x;
                screen_y = 5 + y;
            }
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = exp_icon[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0xCE79; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0x4A49; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0x7BEF; }
                else if (pixel_type2 == 4) { gfx_memory[screen_y * x_render + screen_x] = 0x2104; }
            }
        }
    }
    if (menuOpened == 1) {
        print_string("File explorer", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
        print_string("File explorer", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
    }
    else {
        print_string("File explorer", 11, 22, 0x0000);
        print_string("File explorer", 10, 21, 0xFFFF);
    }
}
void draw_pongbtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 5 + x;
            int screen_y = 444 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = pong_icon[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0xD800; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0x05BF; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0x10A2; }
                else if (pixel_type2 == 4) { gfx_memory[screen_y * x_render + screen_x] = 0xFF9E; }
                else if (pixel_type2 == 5) { gfx_memory[screen_y * x_render + screen_x] = 0x7800; }
            }
        }
    }
    print_string("Pong game", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("Pong game", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_offbtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 5 + x;
            int screen_y = 464 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = off_icon[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0xF800; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0x10A2; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0x5000; }
            }
        }
    }
    print_string("Power control", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("Power control", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_passbtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 5 + x;
            int screen_y = 484 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = pass_icon[y][x];
                if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0xFFE0; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0x0000; }
                else if (pixel_type2 == 4) { gfx_memory[screen_y * x_render + screen_x] = 0xFD20; }
            }
        }
    }
    print_string("Password control", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("Password control", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_panelbtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 4 + x;
            int screen_y = 504 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = panel_icon[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0x3A27; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0xEF7D; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0xAD55; }
            }
        }
    }
    print_string("Control panel", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("Control panel", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_effectbtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 4 + x;
            int screen_y = 524 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = effect_icon[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0xF81F; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0x0000; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0x780F; }
            }
        }
    }
    print_string("Fake virus (epilepsy warning)", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("Fake virus (epilepsy warning)", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_tdbtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 4 + x;
            int screen_y = 546 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = td_icon[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0x04DF; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0x10A2; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0x5EFF; }
                else if (pixel_type2 == 4) { gfx_memory[screen_y * x_render + screen_x] = 0xFFFF; }
                else if (pixel_type2 == 5) { gfx_memory[screen_y * x_render + screen_x] = 0x0254; }
            }
        }
    }
    print_string("3D engine", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("3D engine", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_netbtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 4 + x;
            int screen_y = 566 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = net_icon[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0x05BF; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0x5EFF; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0x10A2; }
                else if (pixel_type2 == 4) { gfx_memory[screen_y * x_render + screen_x] = 0xFFFF; }
                else if (pixel_type2 == 5) { gfx_memory[screen_y * x_render + screen_x] = 0x0254; }
            }
        }
    }
    print_string("Network control", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("Network control", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_synthbtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 4 + x;
            int screen_y = 586 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = synth_icon[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0x5182; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0xFFFF; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0x0000; }
                else if (pixel_type2 == 4) { gfx_memory[screen_y * x_render + screen_x] = 0x07FF; }
            }
        }
    }
    print_string("Synthesizer", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("Synthesizer", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_doombtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 4 + x;
            int screen_y = 606 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = doom_icon[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0x5000; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0xC800; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0xF800; }
                else if (pixel_type2 == 4) { gfx_memory[screen_y * x_render + screen_x] = 0xFFE0; }
            }
        }
    }
    print_string("DOOM (Shareware)", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("DOOM (Shareware)", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_diskbtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 4 + x;
            int screen_y = 626 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char px = disk_icon[y][x];
                if (px == 1) { gfx_memory[screen_y * x_render + screen_x] = 0x10A2; }
                else if (px == 2) { gfx_memory[screen_y * x_render + screen_x] = 0x31A6; }
                else if (px == 3) { gfx_memory[screen_y * x_render + screen_x] = 0x9CD3; }
                else if (px == 4) { gfx_memory[screen_y * x_render + screen_x] = 0xFFFF; }
                else if (px == 5) { gfx_memory[screen_y * x_render + screen_x] = 0xCE79; }
                else if (px == 6) { gfx_memory[screen_y * x_render + screen_x] = 0x07E0; }
                else if (px == 7) { gfx_memory[screen_y * x_render + screen_x] = 0x2104; }
            }
        }
    }
    print_string("Disk benchmark", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("Disk benchmark", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_calcbtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 4 + x;
            int screen_y = 646 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char px = calc_icon[y][x];
                if (px == 1) { gfx_memory[screen_y * x_render + screen_x] = 0x10A2; }
                else if (px == 2) { gfx_memory[screen_y * x_render + screen_x] = 0x5AEB; }
                else if (px == 3) { gfx_memory[screen_y * x_render + screen_x] = 0x0841; }
                else if (px == 4) { gfx_memory[screen_y * x_render + screen_x] = 0xFFFF; }
                else if (px == 5) { gfx_memory[screen_y * x_render + screen_x] = 0xCE79; }
                else if (px == 6) { gfx_memory[screen_y * x_render + screen_x] = 0xFD20; }
            }
        }
    }
    print_string("Calculator", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("Calculator", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void draw_kbtn(int txt_pos_x, int txt_pos_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 4 + x;
            int screen_y = 666 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char px = k_icon[y][x];
                if (px == 1) { gfx_memory[screen_y * x_render + screen_x] = 0x10A2; }
                else if (px == 2) { gfx_memory[screen_y * x_render + screen_x] = 0xFF9E; }
                else if (px == 3) { gfx_memory[screen_y * x_render + screen_x] = 0xF81F; }
                else if (px == 4) { gfx_memory[screen_y * x_render + screen_x] = 0xFFFF; }
                else if (px == 5) { gfx_memory[screen_y * x_render + screen_x] = 0x07FF; }
                else if (px == 6) { gfx_memory[screen_y * x_render + screen_x] = 0xFFE0; }
                else if (px == 7) { gfx_memory[screen_y * x_render + screen_x] = 0x0276; }
                else if (px == 8) { gfx_memory[screen_y * x_render + screen_x] = 0x05E0; }
            }
        }
    }
    print_string("Kaleidoscope", txt_pos_x - 4, txt_pos_y + 16, 0x0000);
    print_string("Kaleidoscope", txt_pos_x - 5, txt_pos_y + 15, 0xFFFF);
}
void synth_app() {
    drag = 1;
    synth_opened = 1;
    render_win();
}
void draw_cursor(int mouse_x, int mouse_y) {
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = mouse_x + x;
            int screen_y = mouse_y + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                cursor_back[y][x] = gfx_memory[screen_y * x_render + screen_x];
                unsigned char pixel_type = mouse_arrow[y][x];
                if (pixel_type == 1) {
                    gfx_memory[screen_y * x_render + screen_x] = 0xFF9E;
                }
                else if (pixel_type == 2) {
                    if (((screen_x + screen_y) & 1) == 0) {
                        gfx_memory[screen_y * x_render + screen_x] = 0x5AEB;
                    }
                }
                else if (pixel_type == 3) {
                    if (((screen_x + screen_y) & 1) == 0) {
                        gfx_memory[screen_y * x_render + screen_x] = 0x10A2;
                    }
                }
            }
        }
    }
}

unsigned char inb(unsigned short port) {
    unsigned char result;
    __asm__ __volatile__("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

char scan_code_to_ascii(unsigned char scan_code) {
    switch (scan_code) {
        case 0x1C: return '\E';
        case 0x0D: return '=';
        case 0x0C: return '-';
        case 0x4A: return '-';
        case 0x01: return 'E';
        case 0x33: return ',';
        case 0x34: return '.';
        case 0x35: return '/';
        case 0x3B: return 'F';
        case 0x3C: return 'S';
        case 0x3D: return 'T';
        case 0x3E: return 'G';
        case 0x3F: return 'C';
        case 0x40: return 'O';
        case 0x41: return 'M';
        case 0x42: return 'N';
        case 0x39: return ' ';
        case 0x2E: return 'c';
        case 0x48: return 'U';
        case 0x50: return 'D';
        case 0x4D: return 'R';
        case 0x4B: return 'L';
        case 0x03: return '2';
        case 0x04: return '3';
        case 0x02: return '1';
        case 0x05: return '4';
        case 0x06: return '5';
        case 0x07: return '6';
        case 0x08: return '7';
        case 0x09: return '8';
        case 0x0A: return '9';
        case 0x0B: return '0';
        case 0x1E: return 'a';
        case 0x30: return 'b';
        case 0x12: return 'e';
        case 0x21: return 'f';
        case 0x22: return 'g';
        case 0x23: return 'h';
        case 0x17: return 'i';
        case 0x24: return 'j';
        case 0x25: return 'k';
        case 0x32: return 'm';
        case 0x31: return 'n';
        case 0x18: return 'o';
        case 0x19: return 'p';
        case 0x10: return 'q';
        case 0x1F: return 's';
        case 0x14: return 't';
        case 0x2F: return 'v';
        case 0x11: return 'w';
        case 0x2D: return 'x';
        case 0x15: return 'y';
        case 0x2C: return 'z';
        case 0x20: return 'd';
        case 0x26: return 'l';
        case 0x13: return 'r';
        case 0x16: return 'u';
        case 0x0E: return 'B';
        default: return 0;
    }
}

void draw_char(char c, int start_x, int start_y, unsigned short color) {
    if (c < 32 || c > 126) return;
    int font_idx = c - 32;
    unsigned char* bitmap = (unsigned char*)max_font + (font_idx * 8);
    for (int y = 0; y < 8; y++) {
        unsigned char row = bitmap[y];
        for (int x = 0; x < 8; x++) {
            if ((row & (0x80 >> x)) != 0) {
                gfx_memory[(start_y + y) * x_render + (start_x + x)] = color;
            }
        }
    }
}
unsigned char bcd_to_binary(unsigned char bcd) {
    return ((bcd & 0xF0) >> 4) * 10 + (bcd & 0x0F);
}
unsigned char read_rtc_register(unsigned char reg) {
    outb(0x70, reg);
    return inb(0x71);
}
void clock() {
    outb(0x70, 0x0A);
    while (inb(0x71) & 0x80);
    unsigned char raw_sec = read_rtc_register(0x00);
    unsigned char raw_min = read_rtc_register(0x02);
    unsigned char raw_hour = read_rtc_register(0x04);
    unsigned char raw_day = read_rtc_register(0x07);
    unsigned char raw_month = read_rtc_register(0x08);
    int sec = bcd_to_binary(raw_sec), min = bcd_to_binary(raw_min), hour = bcd_to_binary(raw_hour), day = bcd_to_binary(raw_day), month = bcd_to_binary(raw_month);
    char s[4], m[4], h[4], d[4], mo[4];
    currentMin = min;
    int_str(sec, s);
    int_str(min, m);
    int_str(hour, h);
    int_str(day, d);
    int_str(month, mo);
    if (hour >= 10) {
        print_string(h, 1213, 704, 0x0000);
        print_string(h, 1212, 703, 0xFFFF);
    }
    else if (hour < 10) {
        print_string("0", 1208, 704, 0x0000);
        print_string("0", 1207, 703, 0xFFFF);
        print_string(h, 1218, 704, 0x0000);
        print_string(h, 1217, 703, 0xFFFF);
    }
    if (min >= 10) {
        print_string(m, 1250, 704, 0x0000);
        print_string(m, 1249, 703, 0xFFFF);
    }
    else if (min < 10) {
        print_string("0", 1250, 704, 0x0000);
        print_string("0", 1249, 703, 0xFFFF);
        print_string(m, 1260, 704, 0x0000);
        print_string(m, 1259, 703, 0xFFFF);
    }
    if (day >= 10) {
        print_string(d, 1142, 704, 0x0000);
        print_string(d, 1141, 703, 0xFFFF);
    }
    else if (day < 10) {
        print_string("0", 1138, 704, 0x0000);
        print_string("0", 1137, 703, 0xFFFF);
        print_string(d, 1146, 704, 0x0000);
        print_string(d, 1145, 703, 0xFFFF);
    }
    if (month >= 10) {
        print_string(mo, 1168, 704, 0x0000);
        print_string(mo, 1167, 703, 0xFFFF);
    }
    else if (month < 10) {
        print_string("0", 1168, 704, 0x0000);
        print_string("0", 1167, 703, 0xFFFF);
        print_string(mo, 1176, 704, 0x0000);
        print_string(mo, 1175, 703, 0xFFFF);
    }
    print_string(":", 1234, 704, 0x0000);
    print_string(":", 1233, 703, 0xFFFF);
    print_string("/", 1158, 704, 0x0000);
    print_string("/", 1157, 703, 0xFFFF);
    if (day == 19 && month == 11 && was_ee == 0) {
        play_sound(523); sleep(80);
        play_sound(659); sleep(80);
        play_sound(784); sleep(80);
        no_sound();
        print_string("The era of 3.9 development has ended. Special release day: 19.11", 6, 6, 0x0000);
        print_string("The era of 3.9 development has ended. Special release day: 19.11", 5, 5, 0xFFFF);
        was_ee = 1;
    }
    if ((month == 12 || month == 1 || month == 2) && show_snow == 1) {
    int x_limit = 10;
    for (int y = 670; y < 695; y++) {
        for (int x = 0; x < x_limit; x++) {
            gfx_memory[y * x_render + x] = 0xFFFF;
        }
        if ((x_limit + 50) <= 1280) {
            x_limit += 50;
        }
    }
    }
}
void draw_menu() {
    menuOpened = 1;
    for (int y = 330; y < 695; y++) {
        for (int x = 0; x < 350; x++) {
            if (y == 330 || x == 0 || x == 349) {
                if (((x + y) & 1) == 0) gfx_memory[y * x_render + x] = 0xFF9E;
                else { continue; }
            }
            else if (y < 340) {
                if (((x + y) & 1) == 0 ) gfx_memory[y * x_render + x] = 0x5AEB;
                else { continue; }
            }
            else if (y < 355) {
                if (((x + y) & 1) == 0) gfx_memory[y * x_render + x] = 0x10A2;
                else { continue; }
            }
            else if (y > 355) {
                if (((x + y) & 1) == 0) gfx_memory[y * x_render + x] = 0x18C3;
                else { continue; }
            }
            else if (y == 355) {
                gfx_memory[y * x_render + x] = 0xFFFF;
            }
        }
    }
    for (int y = 0; y < y_render - 25; y++) {
        for (int x = 0; x < x_render; x++) {
            if ((x > 350 && y < y_render) || (y < 330 && x < 351)) {
                if (((x + y) & 1) == 0) {
                    gfx_memory[y * x_render + x] = 0x1000;
                }
            }
        }
    }
    draw_btn(25, 352);
    draw_cpubtn(25, 372);
    draw_filebtn(25, 392);
    draw_expbtn(25, 412);
    draw_pongbtn(25, 432);
    draw_offbtn(25, 452);
    draw_passbtn(25, 472);
    draw_panelbtn(25, 492);
    draw_effectbtn(25, 512);
    draw_tdbtn(25, 532);
    draw_netbtn(25, 552);
    draw_synthbtn(25, 572);
    draw_doombtn(25, 592);
    draw_diskbtn(25, 612);
    draw_calcbtn(25, 632);
    draw_kbtn(25, 652);
    if (theme == 3) {
        print_string("maxOS 4.3 Abrikos", 114, 341, 0x0000);
        print_string("maxOS 4.3 Abrikos", 113, 340, 0xFFFF);
    }
    else if (theme == 4) {
        print_string("maxOS 4.3 Tora", 124, 341, 0x0000);
        print_string("maxOS 4.3 Tora", 123, 340, 0xFFFF);
    }
    else if (theme == 21) {
        print_string("maxOS 4.3 DOOM: Rip & Tear!", 91, 341, 0x0000);
        print_string("maxOS 4.3 DOOM: Rip & Tear!", 90, 340, 0xFFFF);
    }
    else if (theme == 22) {
        print_string("maxOS 4.3 Matrix", 119, 341, 0x0000);
        print_string("maxOS 4.3 Matrix", 118, 340, 0xFFFF);
    }
    else {
        print_string("maxOS 4.3", 139, 341, 0x0000);
        print_string("maxOS 4.3", 138, 340, 0xFFFF);
    }
}

void glitchvoid() {
    drag = 1;
    unsigned char status = inb(0x64);
    if (status & 0x01) {
        if (status & 0x20) {
            inb(0x60);
            return;
        }
        unsigned char scan_code = inb(0x60);
        if (scan_code == 0x01) {
            while (inb(0x64) & 0x01) { inb(0x60); }
            glitch_timer = 0;
            glitch = 0;
            drag = 0;
            pos_x = 640;
            pos_y = 360;
            draw_window();
            win2_x = 160; win2_y = 177;
            return;
        }
    }
    for (int i = 0; i < 400; i++) {
        glitch_speed = glitch_speed * 1103515245 + 12345;
        unsigned int u_speed = (unsigned int)glitch_speed;
        int rand_pixel = u_speed % 921600;
        glitch_speed = glitch_speed * 1103515245 + 12345;
        unsigned short rand_color = (unsigned short)(glitch_speed & 0xFFFF);
        back_buffer[rand_pixel] = rand_color;
    }
    glitch_timer++;
}

unsigned short rgb565(int r, int g, int b) {
    if (r < 0) { r = 0; }
    if (r > 31) { r = 31; }
    if (g < 0) { g = 0; }
    if (g > 63) { g = 63; }
    if (b < 0) { b = 0; }
    if (b > 31) { b = 31; }
    return (unsigned short)((r << 11) | (g << 5) | b);
}

void draw_window() {
    int win_x = 0;
    int win_y = 695;
    exp_select = 0;
    for (int y = 0; y < y_render; y++) {
        int row_offset = (y << 10) + (y << 8);
        unsigned short row_color = 0x10A2;
        for (int x = 0; x < x_render; x++) {
            if (theme == 1) { row_color = rgb565(2 + (y / 90), 8 + (y / 24), 14 + (y / 42)); }
            if (theme == 2) { row_color = rgb565(12 + (y / 45), 2 + (y / 90), 8 + (y / 45)); }
            if (theme == 3) { row_color = rgb565(16 + (y / 50), 8 + (y / 30), 2 + (y / 90)); }
            if (theme == 4) { row_color = rgb565(16 + (y / 70), 16 + (y / 36), 18 + (y / 90)); }
            if (theme == 5) { row_color = rgb565(0 + (y / 240), 22 + (y / 20), 12 + (y / 55)); }
            if (theme == 6) { row_color = rgb565(2 + (y / 100), 14 + (y / 22), 6 + (y / 65)); }
            if (theme == 7) { row_color = rgb565(14 + (y / 45), 4 + (y / 24), 10 + (y / 50)); }
            if (theme == 8) { row_color = rgb565(17 + (y / 65), 24 + (y / 28), 4 + (y / 65)); }
            if (theme == 9) { row_color = rgb565(7 + (y / 65), 0, 1); }
            if (theme == 10) { row_color = rgb565(1 + (y / 300), 2 + (y / 160), 2 + (y / 180)); }
            if (theme == 11) { row_color = rgb565(0 + (y / 140), 4 + (y / 14), 12 + (y / 38)); }
            if (theme == 12) { row_color = rgb565(8 + (y / 32), 0 + (y / 120), 14 + (y / 38)); }
            if (theme == 13) { row_color = rgb565(0 + (y / 90), 6 + (y / 12), 1); }
            if (theme == 14) { row_color = rgb565(4 + (y / 38), 0 + (y / 80), 10 + (y / 35)); }
            if (theme == 15) {
                if (y < 420) {
                    row_color = rgb565(6 + (y / 25), 0, 14 + (y / 45));
                }
                else {
                    row_color = rgb565(22 + ((y - 420) / 35), 2 + ((y - 420) / 10), 24 - ((y - 420) / 15));
                }
            }
            if (theme == 16) { row_color = rgb565(4 + (y / 28), 0, 1 + (y / 120)); }
            if (theme == 17) { row_color = rgb565(0 + (y / 80), 8 + (y / 13), 6 + (y / 32)); }
            if (theme == 18) { row_color = rgb565(10 + (y / 35), 1 + (y / 18), 2); }
            if (theme == 19) { row_color = rgb565(0, 1 + (y / 22), 3 + (y / 32)); }
            if (theme == 20) { row_color = rgb565(0 + (y / 34), 38 - (y / 22), 18 + (y / 60)); }
            if (theme == 21) {
            if (y < 450) {
                row_color = rgb565(3 + (y / 30), 0, 0);
            }
            else {
                row_color = rgb565(18 + ((y - 450) / 22), (y - 450) / 28, 0);
            }
            }
            if (theme == 22) {
                if (y < 420) {
                    row_color = rgb565(0, 1 + (y / 140), 0);
                }
                else {
                    row_color = rgb565(0, 4 + ((y - 420) / 22), 1 + ((y - 420) / 140));
                }
            }
            gfx_memory[row_offset + x] = row_color;
        }
    }
    for (int y = win_y; y < win_y + win_h; y++) {
        for (int x = win_x; x < win_x + win_w; x++) {
            if (x == 25 || x == 1100 || x == 1108) {
                gfx_memory[y * x_render + x] = 0xC618;
            }
            else if (y == win_y) {
                gfx_memory[y * x_render + x] = 0xFF9E;
            }
            else if (y < win_y + 8) {
                if (((x + y) & 1) == 0) { gfx_memory[y * x_render + x] = 0x5AEB; }
                else { continue; }
            }
            else if (y < win_y + 25) {
                if (((x + y) & 1) == 0) gfx_memory[y * x_render + x] = 0x10A2;
                else { continue; }
            }
        }
    }
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 0;
            int screen_y = 0;
            screen_x = 1120 + x;
            screen_y = 701 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = clock12[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0x2100; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0xFFFA; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0xE60B; }
                else if (pixel_type2 == 4) { gfx_memory[screen_y * x_render + screen_x] = 0x3841; }
            }
        }
    }
    clock();
    disk_marker();
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 7 + x;
            int screen_y = 700 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = clear_icon[y][x];
                if (pixel_type2 == 1) {
                    gfx_memory[screen_y * x_render + screen_x] = 0x5AEB;
                }
                if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0xF77D; }
            }
        }
    }
    draw_expbtn(25, 432);
    if (menuOpened == 1) { draw_menu(); }
    draw_cursor(pos_x, pos_y);
}

void screensaver() {
    drag = 2;
    for (int y = 0; y < y_render; y++) {
        for (int x = 0; x < x_render; x++) {
            unsigned short row_color6 = rgb565(2 + (y / 90), 8 + (y / 24), 14 + (y / 42));
            gfx_memory[y * x_render + x] = row_color6;
        }
    }
    for (int y = 0; y < y_render; y++) {
        for (int x = 0; x < x_render; x++) {
            if (((x + y) & 1) == 0) {
                gfx_memory[y * x_render + x] = 0x10A2;
            }
        }
    }
    int txt_x = 75;
    int txt_y = 25;
    int was_x = 0;
    int was_y = 0;
    while (1) {
        if (inb(0x64) & 0x01) {
            inb(0x60);
            timer = 0;
            drag = 0;
            draw_window();
            update_screen();
            break;
        }
        for (int py = txt_y - 20; py < txt_y + 20; py++) {
            for (int px = txt_x - 70; px < txt_x + 70; px++) {
                unsigned short row_color6 = rgb565(2 + (py / 90), 8 + (py / 24), 14 + (py / 42));
                gfx_memory[py * x_render + px] = row_color6;
            }
        }
        for (int py = txt_y - 20; py < txt_y + 20; py++) {
            for (int px = txt_x - 70; px < txt_x + 70; px++) {
                if (((px + py) & 1) == 0) {
                    gfx_memory[py * x_render + px] = 0x10A2;
                }
            }
        }
        print_string("maxOS", txt_x + 1, txt_y + 1, 0x0000);
        print_string("maxOS", txt_x, txt_y, 0xFF9E);
        if (txt_x < 1200 && was_x == 0) {
            txt_x += 3;
        }
        else {
            txt_x -= 3;
            was_x = 1;
        }
        if (txt_y < 690 && was_y == 0) { txt_y += 3; }
        else {
            txt_y -= 3;
            was_y = 1;
        }
        if (txt_y < 40) { was_y = 0; }
        if (txt_x < 75) { was_x = 0; }
        update_screen();
        sleep(10);
    }
}
void print_string(char* str, int x, int y, unsigned short color) {
    int start_x = x;
    while (*str != 0) {
        if (*str == '\n') {
            x = start_x;
            y += 15;
            str++;
            continue;
        }
        draw_char(*str, x, y, color);
        x += 6;
        str++;
    }
}

unsigned int inl(unsigned short port) {
    unsigned int result;
    __asm__ __volatile__("inl %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

void pass() {
        w_mode = 1;
        drag = 1;
        render_win();
        print_string("Password setup", 168, 183, 0x0000);
        print_string("Password setup", 167, 182, 0xFFFF);
        print_string("Press Enter to set password. Press Esc to exit.", 170, 215, 0x0000);
        print_string("Please, remember your password. You can't login without it.", 170, 230, 0x9000);
        print_string(ftext2, 170, 200, 0x0000);
        update_screen();
        while (1) {
            update_screen();
            unsigned char status = inb(0x64);
            if (status & 0x01) {
                if (status & 0x20) {
                    inb(0x60);
                    continue;
                }
                unsigned char scan_code = inb(0x60);
                if (scan_code == 0x2A || scan_code == 0x36) { shift_p = 1; }
                else if (scan_code == 0xAA || scan_code == 0xB6) { shift_p = 0; }
                if (scan_code < 0x80 && w_mode == 1 && drag != 2 && scan_code != 0x2A && scan_code != 0x36 && scan_code != 0xAA && scan_code != 0xB6) {
                    char ascii_char = scan_code_to_ascii(scan_code);
                    if (shift_p == 0 && ascii_char != '\E' && ascii_char != 'E' && ascii_char != 'F' && ascii_char != 'B' && ascii_char != 'S' && ascii_char != 'U' && ascii_char != 'D' && ascii_char != 'L' && ascii_char != 'R' && ascii_char != 'T' && ascii_char != 'G' && ascii_char != 'C' && ascii_char != 'O' && ascii_char != 'M' && ascii_char != 'N') {
                        if (textid2 < 10) {
                            ftext2[textid2] = ascii_char;
                            textid2++;
                            ftext2[textid2] = '\0';
        render_win();
        print_string("Password setup", 168, 183, 0x0000);
        print_string("Password setup", 167, 182, 0xFFFF);
        print_string("Press Enter to set password. Press Esc to exit.", 170, 215, 0x0000);
        print_string("Please, remember your password. You can't login without it.", 170, 230, 0x9000);
        print_string(ftext2, 170, 200, 0x0000);
        update_screen();
                        }
                    }
                    else if (ascii_char == 'B') {
                        if (textid2 > 0) {
                            textid2--;
                            ftext2[textid2] = '\0';
        render_win();
        print_string("Password setup", 168, 183, 0x0000);
        print_string("Password setup", 167, 182, 0xFFFF);
        print_string("Press Enter to set password. Press Esc to exit.", 170, 215, 0x0000);
        print_string("Please, remember your password. You can't login without it.", 170, 230, 0x9000);
        print_string(ftext2, 170, 200, 0x0000);
        update_screen();
                        }
                    }
                    if (shift_p == 1 && ascii_char != '00') {
                        if (textid2 < 10) {
                            if (ascii_char == '=') {
                                ftext2[textid2] = '+';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '1') {
                                ftext2[textid2] = '!';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '2') {
                                ftext2[textid2] = '@';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '3') {
                                ftext2[textid2] = '#';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '4') {
                                ftext2[textid2] = '$';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '5') {
                                ftext2[textid2] = '%';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '6') {
                                ftext2[textid2] = '^';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '7') {
                                ftext2[textid2] = '&';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '8') {
                                ftext2[textid2] = '*';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '9') {
                                ftext2[textid2] = '(';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '0') {
                                ftext2[textid2] = ')';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'F') {
                                text_col = 0x0000;
                                print_string(ftext2, 170, 200, text_col);
                            }
                            if (ascii_char == 'S') {
                                text_col = 0x0112;
                                print_string(ftext2, 170, 200, text_col);
                            }
                            if (ascii_char == 'T') {
                                text_col = 0x9000;
                                print_string(ftext2, 170, 200, text_col);
                            }
                            if (ascii_char == 'G') {
                                text_col = 0x9400;
                                print_string(ftext2, 170, 200, text_col);
                            }
                            if (ascii_char == 'C') {
                                text_col = 0x0320;
                                print_string(ftext2, 170, 200, text_col);
                            }
                            if (ascii_char == 'q') {
                                ftext2[textid2] = 'Q';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'w') {
                                ftext2[textid2] = 'W';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'e') {
                                ftext2[textid2] = 'E';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'r') {
                                ftext2[textid2] = 'R';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 't') {
                                ftext2[textid2] = 'T';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'y') {
                                ftext2[textid2] = 'Y';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'u') {
                                ftext2[textid2] = 'U';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'i') {
                                ftext2[textid2] = 'I';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'o') {
                                ftext2[textid2] = 'O';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'p') {
                                ftext2[textid2] = 'P';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'a') {
                                ftext2[textid2] = 'A';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 's') {
                                ftext2[textid2] = 'S';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'd') {
                                ftext2[textid2] = 'D';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'f') {
                                ftext2[textid2] = 'F';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'g') {
                                ftext2[textid2] = 'G';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'h') {
                                ftext2[textid2] = 'H';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'j') {
                                ftext2[textid2] = 'J';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'k') {
                                ftext2[textid2] = 'K';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'l') {
                                ftext2[textid2] = 'L';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'z') {
                                ftext2[textid2] = 'Z';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'x') {
                                ftext2[textid2] = 'X';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'c') {
                                ftext2[textid2] = 'C';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'v') {
                                ftext2[textid2] = 'V';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'b') {
                                ftext2[textid2] = 'B';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'n') {
                                ftext2[textid2] = 'N';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'm') {
                                ftext2[textid2] = 'M';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
        render_win();
        print_string("Password setup", 168, 183, 0x0000);
        print_string("Password setup", 167, 182, 0xFFFF);
        print_string("Press Enter to set password. Press Esc to exit.", 170, 215, 0x0000);
        print_string("Please, remember your password. You can't login without it.", 170, 230, 0x9000);
        print_string(ftext2, 170, 200, 0x0000);
        update_screen();
                        }
                    }
                    else if (ascii_char == '\E') {
                        if (disk_exists == 1) {
                            write(ftext2, 5012);
                            w_mode = 0;
                            drag = 0;
                            draw_window();
                            break;
                        }
                        else {
                            play_sound(100); sleep(60); no_sound();
                            sleep(60);
                            play_sound(100); sleep(60); no_sound();
                        }
                    }
                    else if (ascii_char == 'E') {
                        w_mode = 0;
                        drag = 0;
                        draw_window();
                        break;
                    }
                }
            }
        }
    }

void login_visual() {
    for (int y = 0; y < y_render; y++) {
        int row_offset = (y << 10) + (y << 8);
        for (int x = 0; x < x_render; x++) {
            unsigned short row_color4 = rgb565(2 + (y / 90), 8 + (y / 24), 14 + (y / 42));
            gfx_memory[row_offset + x] = row_color4;
        }
    }
    for (int y = 0; y < y_render; y++) {
        for (int x = 0; x < x_render; x++) {
            if (((x + y) & 1) == 0) {
                gfx_memory[y * x_render + x] = 0x1000;
            }
            else {
                continue;
            }
        }
    }
    for (int y = 0; y < y_render; y++) {
        for (int x = 0; x < x_render; x++) {
            if (((x + y) & 1) == 0) {
                if (y >= 386 && y < 392) {
                    gfx_memory[y * x_render + x] = 0x5AEB;
                }
                else if (y >= 392 && y <= 404) {
                    gfx_memory[y * x_render + x] = 0x10A2;
                }
            }
            if (y == 385 || y == 405) { gfx_memory[y * x_render + x] = 0xFF9E; }
        }
    }
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 10 + x;
            int screen_y = 370 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = pass_icon[y][x];
                if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0xFFE0; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0x0000; }
                else if (pixel_type2 == 4) { gfx_memory[screen_y * x_render + screen_x] = 0xFD20; }
            }
        }
    }
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 12; x++) {
            int screen_x = 0;
            int screen_y = 0;
            screen_x = 1120 + x;
            screen_y = 701 + y;
            if (screen_x < x_render && screen_y < y_render && screen_x >= 0 && screen_y >= 0) {
                unsigned char pixel_type2 = clock12[y][x];
                if (pixel_type2 == 1) { gfx_memory[screen_y * x_render + screen_x] = 0x2100; }
                else if (pixel_type2 == 2) { gfx_memory[screen_y * x_render + screen_x] = 0xFFFA; }
                else if (pixel_type2 == 3) { gfx_memory[screen_y * x_render + screen_x] = 0xE60B; }
                else if (pixel_type2 == 4) { gfx_memory[screen_y * x_render + screen_x] = 0x3841; }
            }
        }
    }
    print_string("Have a great session!", 16, 16, 0x0000);
    print_string("Have a great session!", 15, 15, 0xFF9E);
    print_string("Enter password:", 31, 374, 0x0000);
    print_string("Enter password:", 30, 373, 0xFF9E);
    print_string(ftext2, 134, 374, 0x0000);
    print_string(ftext2, 133, 373, 0xFF9E);
    print_string("Press enter to login", 9, 416, 0x0000);
    print_string("Press enter to login", 8, 415, 0xFFFF);
    clock();
}

void login_screen() {
        w_mode = 1;
        drag = 3;
        char read_pass[15];
        read(5012, read_pass);

    login_visual();
        while (1) {
            unsigned char raw_min = read_rtc_register(0x02);
            int m = bcd_to_binary(raw_min);
            if (currentMin != m) {
                currentMin = m;
                login_visual();
            }
            update_screen();
            sleep(10);
            unsigned char status = inb(0x64);
            if (status & 0x01) {
                if (status & 0x20) {
                    inb(0x60);
                    continue;
                }
                unsigned char scan_code = inb(0x60);
                if (scan_code == 0x2A || scan_code == 0x36) { shift_p = 1; }
                else if (scan_code == 0xAA || scan_code == 0xB6) { shift_p = 0; }
                if (scan_code < 0x80 && w_mode == 1 && drag != 2 && scan_code != 0x2A && scan_code != 0x36 && scan_code != 0xAA && scan_code != 0xB6) {
                    char ascii_char = scan_code_to_ascii(scan_code);
                    if (shift_p == 0 && ascii_char != '\E' && ascii_char != 'E' && ascii_char != 'F' && ascii_char != 'B' && ascii_char != 'S' && ascii_char != 'U' && ascii_char != 'D' && ascii_char != 'L' && ascii_char != 'R' && ascii_char != 'T' && ascii_char != 'G' && ascii_char != 'C' && ascii_char != 'O' && ascii_char != 'M' && ascii_char != 'N') {
                        if (textid2 < 10) {
                            ftext2[textid2] = ascii_char;
                            textid2++;
                            ftext2[textid2] = '\0';
                            login_visual();
                        }
                    }
                    else if (ascii_char == 'B') {
                        if (textid2 > 0) {
                            textid2--;
                            ftext2[textid2] = '\0';
                        }
                        login_visual();
                    }
                    if (shift_p == 1 && ascii_char != '00') {
                        if (textid2 < 10) {
                            if (ascii_char == '=') {
                                ftext2[textid2] = '+';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '1') {
                                ftext2[textid2] = '!';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '2') {
                                ftext2[textid2] = '@';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '3') {
                                ftext2[textid2] = '#';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '4') {
                                ftext2[textid2] = '$';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '5') {
                                ftext2[textid2] = '%';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '6') {
                                ftext2[textid2] = '^';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '7') {
                                ftext2[textid2] = '&';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '8') {
                                ftext2[textid2] = '*';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '9') {
                                ftext2[textid2] = '(';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == '0') {
                                ftext2[textid2] = ')';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'F') {
                                text_col = 0x0000;
                                print_string(ftext2, 170, 200, text_col);
                            }
                            if (ascii_char == 'S') {
                                text_col = 0x0112;
                                print_string(ftext2, 170, 200, text_col);
                            }
                            if (ascii_char == 'T') {
                                text_col = 0x9000;
                                print_string(ftext2, 170, 200, text_col);
                            }
                            if (ascii_char == 'G') {
                                text_col = 0x9400;
                                print_string(ftext2, 170, 200, text_col);
                            }
                            if (ascii_char == 'C') {
                                text_col = 0x0320;
                                print_string(ftext2, 170, 200, text_col);
                            }
                            if (ascii_char == 'q') {
                                ftext2[textid2] = 'Q';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'w') {
                                ftext2[textid2] = 'W';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'e') {
                                ftext2[textid2] = 'E';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'r') {
                                ftext2[textid2] = 'R';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 't') {
                                ftext2[textid2] = 'T';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'y') {
                                ftext2[textid2] = 'Y';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'u') {
                                ftext2[textid2] = 'U';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'i') {
                                ftext2[textid2] = 'I';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'o') {
                                ftext2[textid2] = 'O';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'p') {
                                ftext2[textid2] = 'P';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'a') {
                                ftext2[textid2] = 'A';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 's') {
                                ftext2[textid2] = 'S';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'd') {
                                ftext2[textid2] = 'D';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'f') {
                                ftext2[textid2] = 'F';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'g') {
                                ftext2[textid2] = 'G';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'h') {
                                ftext2[textid2] = 'H';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'j') {
                                ftext2[textid2] = 'J';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'k') {
                                ftext2[textid2] = 'K';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'l') {
                                ftext2[textid2] = 'L';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'z') {
                                ftext2[textid2] = 'Z';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'x') {
                                ftext2[textid2] = 'X';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'c') {
                                ftext2[textid2] = 'C';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'v') {
                                ftext2[textid2] = 'V';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'b') {
                                ftext2[textid2] = 'B';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'n') {
                                ftext2[textid2] = 'N';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            if (ascii_char == 'm') {
                                ftext2[textid2] = 'M';
                                textid2++;
                                ftext2[textid2] = '\0';
                            }
                            login_visual();
                        }
                    }
                    else if (ascii_char == '\E') {
                        if (disk_exists == 1 && str_cmp(ftext2, read_pass)) {
                            sleep(250);
                            w_mode = 0;
                            drag = 0;
                            draw_window();
                            break;
                        }
                        else {
                            play_sound(100); sleep(60); no_sound();
                            sleep(60);
                            play_sound(100); sleep(60); no_sound();
                        }
                    }
                }
            }
        }
    }

void update_screen() {
    if (night_light == 0) {
        __asm__ __volatile__ (
            "pushl %%esi\n\t"
            "pushl %%edi\n\t"
            "cld\n\t"
            "rep movsl\n\t"
            "popl %%edi\n\t"
            "popl %%esi"
            :
            : "D"(real_framebuffer), "S"(back_buffer), "c"(460800)
            : "memory"
        );
    }
    else {
        for (int i = 0; i < 921600; i++) {
            unsigned short c = back_buffer[i];
            unsigned short r = (c >> 11) & 0x1F;
            unsigned short g = ((c >> 5) & 0x3F) * 7 >> 3;
            unsigned short b = (c & 0x1F) >> 2;
            real_framebuffer[i] = (r << 11) | (g << 5) | b;
        }
    }
}

void outl(unsigned short port, unsigned int data) {
    __asm__ __volatile__("outl %0, %1" : : "a"(data), "Nd"(port));
}