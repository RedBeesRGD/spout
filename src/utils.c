#include <stdio.h>
#include <stdlib.h>
#include <gccore.h>
#include <string.h>
#include <ogc/machine/processor.h>
#include <wiiuse/wpad.h>

#include "utils.h"
#include "console_info.h"

char *bytes_to_str(void* bytes, size_t bytes_len, char* str) {
	for (int i = 0; i < bytes_len; i++) {
		snprintf(str + i * 3, 4, "%02x ", ((const u8 *)bytes)[i]);
	}

	if (bytes_len == 0) {
		str[0] = '\0';
	}

	return str;
}

int print_color(const char *color, const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    fputs(color, stdout);
    int n = vprintf(fmt, args);
    fputs(COLOR_RESET, stdout);
    va_end(args);
    return n;
}

u8 get_dolphin_type( void ) {
	#ifndef GAMECUBE_BUILD
	int fd = IOS_Open("/dev/dolphin", 1);
	if(fd >= 0) {
		IOS_Close(fd);
		return ConsoleType_DolphinWii;
	}
	IOS_Close(fd);
	#else
	// thanks Raiiri
	// Checks reload stub. Won't work if 'enable cheats' is checked
	// TODO: find a better way (some unemulated register?)
	if(read32(0x80001800) == 0 && read32(0x80001804) == 'STUB') {
		return ConsoleType_DolphinGC;
	}
	#endif
	return 0;
}

u32 wait_for_pad( void ) {
	u32 pressed_g = 0;
	u32 pressed_w = 0;

	while (1) {
		#ifndef GAMECUBE_BUILD
		WPAD_ScanPads();
		#endif
		PAD_ScanPads();

		pressed_g = PAD_ButtonsDown(0);
		#ifndef GAMECUBE_BUILD
		pressed_w = WPAD_ButtonsDown(0);
		#endif

		if (pressed_g || pressed_w) break;
	}

	if ((pressed_g == PAD_BUTTON_A) || (pressed_w == WPAD_BUTTON_A)) {
	   return BUTTON_A;
  	}

	if ((pressed_g == PAD_BUTTON_B) || (pressed_w == WPAD_BUTTON_B)) {
		return BUTTON_B;
	}

	if ((pressed_g == PAD_BUTTON_START) || (pressed_w == WPAD_BUTTON_HOME)) {
		return BUTTON_START;
	}

	if ((pressed_g == PAD_BUTTON_UP) || (pressed_w == WPAD_BUTTON_UP)) {
		return BUTTON_UP;
	}

	if ((pressed_g == PAD_BUTTON_DOWN) || (pressed_w == WPAD_BUTTON_DOWN)) {
		return BUTTON_DOWN;
	}

	return BUTTON_UNK;
}

bool is_wii(u8 index) {
	if(index == ConsoleType_Wii || index == ConsoleType_DolphinWii) return 1;
	return 0;
}

bool is_gc(u8 index) {
	if(index == ConsoleType_GameCube || index == ConsoleType_DolphinGC) return 1;
	return 0;
}

void get_size_string(u32 bytes, char *buf, size_t buf_size) {
    static const char *units[] = {"B", "KiB", "MiB", "GiB"};
    int shift = 0;
    while (shift < 30 && (bytes >> shift) >= 1024) {
        shift += 10;
    }
    u32 size = bytes >> shift;
    u32 leftover = bytes & ((1u << shift) - 1);
    u32 tenths = (u32)(((u64)leftover * 10) >> shift);
    if (tenths) {
        snprintf(buf, buf_size, "%u.%u %s", (unsigned)size, (unsigned)tenths, units[shift / 10]);
    } else {
        snprintf(buf, buf_size, "%u %s", (unsigned)size, units[shift / 10]);
    }
}

u32 get_splash_size( void ) { // thanks Swiss
	if(SPLASH_GLOBAL) return SPLASH_GLOBAL;
	switch (MEM_CFG & 7) { // TODO: Chip config info from BS1
        	case 0: // 16MiB
            		return 0x1000000;
            		break;
        	case 1: case 4: // 32MiB
            		return 0x2000000;
            		break;
        	case 2: case 6: // 24MiB
            		return 0x1800000;
            		break;
        	case 3: case 7: // 48MiB
            		return 0x3000000;
            		break;
        	case 5: // 64MiB
            		return 0x4000000;
            		break;
		default:
	    		return (u32)(MEM_CFG & 7); // Will produce broken output later, but this really should
					     // never happen anyways..
	    		break;
    		}
}

u32 get_gddr_size( void ) { // thanks libogc-rice
	if(GDDR_GLOBAL) return GDDR_GLOBAL;

	return(1 << (32 - cntlzw(((0x20000 >> GDDR_RANKSEL) & 0x3f000) | ((GDDR_ROWMSK << GDDR_ROWSEL) & 0x3ffff)) + 10));
}
