#ifndef _WIN32

#include "internal/impl_unix.h"
#include "xcurses.h"
#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

namespace {
constexpr int default_lines = 24;
constexpr int default_cols = 80;
static struct termios original_term;
static struct termios raw_term;

void terminal_init() {
  if (tcgetattr(STDIN_FILENO, &original_term) == -1)
    return;
  raw_term = original_term;
  raw_term.c_iflag &= ~(IXON | ICRNL);
  raw_term.c_lflag &= ~(ICANON | ECHO | IEXTEN);
  raw_term.c_cc[VMIN] = 1;
  raw_term.c_cc[VTIME] = 0;
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_term);
}

void terminal_shutdown() { tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_term); }

static int read_byte() {
  unsigned char ch;
  if (read(STDIN_FILENO, &ch, 1) == 1) {
    return ch;
  }
  return -1;
}

static int read_byte_timeout(int timeout_ms) {
  fd_set readfds;
  FD_ZERO(&readfds);
  FD_SET(STDIN_FILENO, &readfds);

  struct timeval timeout;
  timeout.tv_sec = timeout_ms / 1000;
  timeout.tv_usec = (timeout_ms % 1000) * 1000;

  int result = select(STDIN_FILENO + 1, &readfds, nullptr, nullptr, &timeout);
  if (result > 0 && FD_ISSET(STDIN_FILENO, &readfds)) {
    return read_byte();
  }
  return -1; // Timeout or error
}

int terminal_getch() {
  int ch = read_byte();
  if (ch == 27) { // Escape sequence
    int next_ch =
        read_byte_timeout(100); // Wait for the next byte with a timeout
    if (next_ch == -1) {
      return xcurses::KEY_ESCAPE; // Just an escape key press
    }
    if (next_ch == '[') {
      int arrow_key = read_byte_timeout(100);
      switch (arrow_key) {
      case 'A':
        return xcurses::KEY_UP;
      case 'B':
        return xcurses::KEY_DOWN;
      case 'C':
        return xcurses::KEY_RIGHT;
      case 'D':
        return xcurses::KEY_LEFT;
      default:
        return xcurses::KEY_NONE; // Unrecognized
      }
    }
    return xcurses::KEY_NONE; // Unrecognized
  }
  return ch;
}
} // namespace

void xcurses::internal::UnixBackend::initscr() {
  terminal_init();
  lines_ = GetLines();
  cols_ = GetCols();
}

void xcurses::internal::UnixBackend::endwin() { terminal_shutdown(); }

void xcurses::internal::UnixBackend::keypad(void *win, bool bf) {
  // Not implemented for Unix backend
}

int xcurses::internal::UnixBackend::getch() { return terminal_getch(); }

void xcurses::internal::UnixBackend::move(int y, int x) {
  printf("\033[%d;%dH", y + 1, x + 1);
}

void xcurses::internal::UnixBackend::addstr(const char *str) {
  if (str) {
    fputs(str, stdout);
  }
}

void xcurses::internal::UnixBackend::clrtoeol() { printf("\033[K"); }

void xcurses::internal::UnixBackend::attron(int attrs) {
  if (attrs & A_STANDOUT) {
    printf("\033[7m");
  }
  if (attrs & A_UNDERLINE) {
    printf("\033[4m");
  }
  if (attrs & A_REVERSE) {
    printf("\033[7m");
  }
  if (attrs & A_BLINK) {
    printf("\033[5m");
  }
  if (attrs & A_DIM) {
    printf("\033[2m");
  }
  if (attrs & A_BOLD) {
    printf("\033[1m");
  }
  if (attrs & A_PROTECT) {
    printf("\033[8m");
  }
  if (attrs & A_INVIS) {
    printf("\033[8m");
  }
  if (attrs & A_ITALIC) {
    printf("\033[3m");
  }
}

void xcurses::internal::UnixBackend::attroff(int attrs) {
  if (attrs & A_STANDOUT) {
    printf("\033[0m");
  }
  if (attrs & A_UNDERLINE) {
    printf("\033[24m");
  }
  if (attrs & A_REVERSE) {
    printf("\033[27m");
  }
  if (attrs & A_BLINK) {
    printf("\033[25m");
  }
  if (attrs & A_DIM) {
    printf("\033[2m");
  }
  if (attrs & A_BOLD) {
    printf("\033[22m");
  }
  if (attrs & A_PROTECT) {
    printf("\033[8m");
  }
  if (attrs & A_INVIS) {
    printf("\033[8m");
  }
  if (attrs & A_ITALIC) {
    printf("\033[3m");
  }
}

int xcurses::internal::UnixBackend::GetLines() const {
  struct winsize w{};
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
  return w.ws_row > 0 ? w.ws_row : default_lines;
}

int xcurses::internal::UnixBackend::GetCols() const {
  struct winsize w{};
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
  return w.ws_col > 0 ? w.ws_col : default_cols;
}
#endif
