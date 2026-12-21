#ifndef XCURSES_H
#define XCURSES_H

// WINDOW abstraction is not implemented.
// Planned.
namespace xcurses {

// Text attributes
enum Style {
  A_NORMAL = 0,
  A_STANDOUT = 1 << 0,
  A_UNDERLINE = 1 << 1,
  A_REVERSE = 1 << 2,
  A_BLINK = 1 << 3,
  A_DIM = 1 << 4,
  A_BOLD = 1 << 5,
  A_PROTECT = 1 << 6,
  A_INVIS = 1 << 7,
  A_ITALIC = 1 << 8
};

// Special keyboard keys
enum Key {
  KEY_NONE = 0x100,
  KEY_UP,
  KEY_DOWN,
  KEY_LEFT,
  KEY_RIGHT,
  KEY_HOME,
  KEY_END,
  KEY_BACKSPACE,
  KEY_DELETE,
  KEY_INSERT,
  KEY_ENTER,
  KEY_PAGE_UP,
  KEY_PAGE_DOWN,
  KEY_TAB,
  KEY_BTAB,
  KEY_ESCAPE,
  KEY_F1,
  KEY_F2,
  KEY_F3,
  KEY_F4,
  KEY_F5,
  KEY_F6,
  KEY_F7,
  KEY_F8,
  KEY_F9,
  KEY_F10,
  KEY_F11,
  KEY_F12,
  KEY_RESIZE
};

void initscr();
void endwin();

void keypad(void *win, bool bf);
int getch();

void move(int y, int x);
void clrtoeol();

extern int LINES;
extern int COLS;

void attron(int attrs);
void attroff(int attrs);

void clear();
void mvaddstr(int y, int x, const char *str);

} // namespace xcurses

#endif // XCURSES_H
