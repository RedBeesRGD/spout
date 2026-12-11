#include <stdio.h>
#include <stdlib.h>
#include <gccore.h>
#include <string.h>
#include <ogc/machine/processor.h>
#include <ogc/ipc.h>
#include <ogc/system.h>
#include <ogc/dvd.h>
#include <wiiuse/wpad.h>

#include "console_info.h"
#include "utils.h"
#include "menu.h"
#include "otp.h"
#include "main.h"

#ifndef GAMECUBE_BUILD
#include "3rdparty/libhaxx.h"
#include "3rdparty/libseeprom.h"
#endif

int gRow = 0;
int gColumn = 0;

#define TEXT_BASE_COL 3
#define CURSOR "->"

enum MainMenuOpt {
	#ifndef GAMECUBE_BUILD
	MainMenu_ViewOtp,
	#endif
//	MainMenu_ViewSeeprom,
	MainMenu_Exit,
	MainMenu_Count
};

struct Menu {
	const char **menu_str;
	int enum_last;
	int baserow;
	int (*handler)(int);
};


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

u8 row_to_opt(u8 row, u8 baserow) {
	return row - baserow;
}

u8 get_max_opt(u8 count, u8 baserow) {
	return (count + (baserow-1));
}

void cursor_set(u8 row, u8 column) {
	printf("\033[%i;%iH", row, column);
}

void text_newline() {
	printf("\n\033[%iC", TEXT_BASE_COL);
}

void subscreen(int baserow) {
	cursor_set(baserow, 0);
	printf("\033[J");

	cursor_set(baserow, TEXT_BASE_COL);
}

int main_menu_handler(int opt) {
	switch(opt) {
		#ifndef GAMECUBE_BUILD
		case MainMenu_ViewOtp:
			print_otp();
			break;
		#endif
	//	case MainMenu_ViewSeeprom:
	//		break;
		case MainMenu_Exit:
			exit(0);
		default:
			break;
	}

	return 0;
}


void do_menu(struct Menu* menu) {
	gRow = menu->baserow;
	cursor_set(menu->baserow - 1, 0);

	printf("\033[2K");

	u8 max_opt = get_max_opt(menu->enum_last, menu->baserow);
	
	while (1) {
		subscreen(menu->baserow);
		cursor_set(menu->baserow, 0);

		for (int i = 0; i < menu->enum_last; i++) {
			if (i == row_to_opt(gRow, menu->baserow)) {
				printf("   ");
				print_color(INVERTED, "%s\n", menu->menu_str[i]);
			} else {
				printf("   %s\n", menu->menu_str[i]);
			}
		}

		cursor_set(gRow, gColumn);

		printf(CURSOR);

		switch (wait_for_pad()) {
			case BUTTON_DOWN:
				if ((gRow + 1) > max_opt) break;
				gRow++;
				continue;
				break;
			case BUTTON_UP:
				if ((gRow - 1) < menu->baserow) break;
				gRow--;
				continue;
				break;
			case BUTTON_A:
				menu->handler(row_to_opt(gRow, menu->baserow));
				break;
			default:
				break;
			}
	}
}

void do_main_menu() {
	#ifndef GAMECUBE_BUILD
	const char *items[] = { "View OTP info", "Exit"};
	#else
	const char *items[] = { "Exit" };
	#endif 

	struct Menu main_menu = {
		.menu_str = items,
		.enum_last = MainMenu_Count,
		.baserow = 15,
		.handler = main_menu_handler,
	};

	print_console_info();
	do_menu(&main_menu);
}




