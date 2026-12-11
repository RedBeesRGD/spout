#ifndef _MENU_H_
#define _MENU_H_


#define RED     "\x1b[31;1m"
#define GREEN   "\x1b[32;1m"
#define YELLOW  "\x1b[33;1m"
#define BLUE    "\x1b[34;1m"
#define GREY    "\x1b[30;1m"

#define INVERTED "\x1b[47m\x1b[30m"

#define COLOR_RESET "\x1b[39m\x1b[40m"

void do_main_menu();
void subscreen(int baserow);
void text_newline();

#endif
