#ifdef _WIN32
#ifndef XCURSES_INTERNAL_IMPL_WINDOWS_H
#define XCURSES_INTERNAL_IMPL_WINDOWS_H

#include "backend.h"

namespace xcurses {
namespace internal {
class WindowsBackend : public IBackend {
public:
  void initscr() override;
  void endwin() override;

  void keypad(void *win, bool bf) override;
  int getch() override;

  void move(int y, int x) override;
  void addstr(const char *str) override;

  void clrtoeol() override;

  int GetLines() const override;
  int GetCols() const override;

  void attron(int attrs) override;
  void attroff(int attrs) override;

private:
  int lines_ = 0;
  int cols_ = 0;
};
} // namespace internal
} // namespace xcurses

#endif // XCURSES_INTERNAL_IMPL_WINDOWS_H
#endif
