#include "xcurses.h"
#include "internal/backend.h"
#include <memory>
#include <stdexcept>

#ifdef _WIN32
#include "internal/impl_windows.h"
#else
#include "internal/impl_unix.h"
#endif

int xcurses::LINES = 0;
int xcurses::COLS = 0;

namespace {
std::unique_ptr<xcurses::internal::IBackend> backend;

void InitializeBackend() {
#ifdef _WIN32
  backend = std::make_unique<xcurses::internal::WindowsBackend>();
#else
  backend = std::make_unique<xcurses::internal::UnixBackend>();
#endif
}

bool CheckBackendInitialized() {
  if (!backend) {
    throw std::runtime_error("Backend not initialized. Call initscr() first.");
  }
  return true;
}
} // namespace

void xcurses::initscr() {
  if (!backend) {
    InitializeBackend();
  }
  backend->initscr();
}

void xcurses::endwin() {
  CheckBackendInitialized();
  if (backend) {
    backend->endwin();
  }
}

void xcurses::keypad(void *win, bool bf) {
  CheckBackendInitialized();
  backend->keypad(win, bf);
}

int xcurses::getch() {
  CheckBackendInitialized();
  return backend->getch();
}

void xcurses::move(int y, int x) {
  CheckBackendInitialized();
  backend->move(y, x);
}

void xcurses::clrtoeol() {
  CheckBackendInitialized();
  backend->clrtoeol();
}

void xcurses::attron(int attrs) {
  CheckBackendInitialized();
  backend->attron(attrs);
}

void xcurses::attroff(int attrs) {
  CheckBackendInitialized();
  backend->attroff(attrs);
}

void xcurses::clear() {
  CheckBackendInitialized();
  backend->move(0, 0);
  backend->clrtoeol();
}

void xcurses::mvaddstr(int y, int x, const char *str) {
  CheckBackendInitialized();
  backend->move(y, x);
  backend->addstr(str);
}
