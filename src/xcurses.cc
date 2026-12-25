#include "xcurses.h"
#ifdef _WIN32

int LINES = 0;
int COLS = 0;
void initscr() { initscr(); }

void endwin() {}

void keypad(void *win, bool bf) {}

int getch() {}

void move(int y, int x) {}

void clrtoeol() {}

void attron(int attrs) {}

void attroff(int attrs) {}

void clear() {}

void mvaddstr(int y, int x, const char *str) {}

#endif
