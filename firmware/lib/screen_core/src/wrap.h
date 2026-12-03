// Word wrap for answers on a fixed-width font: splits text into lines of at
// most cols characters (UTF-8 aware), breaking at spaces where it can.
#pragma once
#include <stddef.h>

namespace screen {

inline int utf8Len(const char* s, size_t bytes) {
  int n = 0;
  for (size_t i = 0; i < bytes; i++)
    if (((unsigned char)s[i] & 0xC0) != 0x80) n++;
  return n;
}

// Calls line(start, bytes) for each line. Returns the number of lines.
template <typename F>
int wrapText(const char* s, int cols, F line) {
  int lines = 0;
  if (cols < 1) cols = 1;
  while (*s) {
    if (*s == '\n') {
      line(s, 0);
      lines++;
      s++;
      continue;
    }
    // Walk up to cols characters or a newline.
    const char* p = s;
    const char* lastSpace = nullptr;
    int chars = 0;
    while (*p && *p != '\n' && chars < cols) {
      if (*p == ' ') lastSpace = p;
      p++;
      while (((unsigned char)*p & 0xC0) == 0x80) p++;
      chars++;
    }
    const char* end = p;
    const char* next = p;
    if (*p && *p != '\n' && *p != ' ' && lastSpace) {
      end = lastSpace;
      next = lastSpace + 1;
    } else if (*p == ' ') {
      next = p + 1;
    } else if (*p == '\n') {
      next = p + 1;
    }
    line(s, (size_t)(end - s));
    lines++;
    s = next;
  }
  return lines;
}

}  // namespace screen
