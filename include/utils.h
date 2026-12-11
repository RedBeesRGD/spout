#ifndef _UTILS_H_
#define _UTILS_H_

#define BUTTON_A 0x0800
#define BUTTON_B 0x0400
#define BUTTON_START 0x8000
#define BUTTON_UP 0x0008
#define BUTTON_DOWN 0x0004
#define BUTTON_UNK 0x777

#define RED     "\x1b[31;1m"
#define GREEN   "\x1b[32;1m"
#define YELLOW  "\x1b[33;1m"
#define BLUE    "\x1b[34;1m"
#define GREY    "\x1b[30;1m"

#define INVERTED "\x1b[47m\x1b[30m"

#define COLOR_RESET "\x1b[39m\x1b[40m"

int print_color(const char *color, const char *fmt, ...);

u8 get_dolphin_type( void );
u32 wait_for_pad( void );
bool is_wii(u8 index);
bool is_gc(u8 index);
void get_size_string(u32 value, char *buf, size_t buf_size);
u32 get_splash_size( void );
u32 get_gddr_size( void );
char *bytes_to_str(void* bytes, size_t bytes_len, char* str);

#endif
