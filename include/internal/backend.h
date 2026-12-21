#ifndef XCURSES_INTERNAL_BACKEND_H
#define XCURSES_INTERNAL_BACKEND_H

namespace xcurses {
namespace internal {

class IBackend {
public:
  virtual ~IBackend() = default;

  virtual void initscr() = 0;
  virtual void endwin() = 0;

  virtual void keypad(void *win, bool bf) = 0;
  virtual int getch() = 0;

  virtual void move(int y, int x) = 0;
  virtual void addstr(const char *str) = 0;
  virtual void clrtoeol() = 0;

  virtual int GetLines() const = 0;
  virtual int GetCols() const = 0;

  virtual void attron(int attrs) = 0;
  virtual void attroff(int attrs) = 0;
};

} // namespace internal
} // namespace xcurses

#endif // XCURSES_INTERNAL_BACKEND_H
