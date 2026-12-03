#include "json_mini.h"

#include <stdio.h>
#include <string.h>

namespace screen {

bool jsonEscape(const char* s, char* out, size_t n) {
  size_t k = 0;
  auto put = [&](char c) {
    if (k + 1 >= n) return false;
    out[k++] = c;
    return true;
  };
  for (const unsigned char* p = (const unsigned char*)s; *p; p++) {
    unsigned char c = *p;
    bool ok = true;
    switch (c) {
      case '"': ok = put('\\') && put('"'); break;
      case '\\': ok = put('\\') && put('\\'); break;
      case '\n': ok = put('\\') && put('n'); break;
      case '\r': ok = put('\\') && put('r'); break;
      case '\t': ok = put('\\') && put('t'); break;
      default:
        if (c < 0x20) {
          char u[7];
          snprintf(u, sizeof u, "\\u%04x", c);
          for (char* q = u; *q && ok; q++) ok = put(*q);
        } else {
          ok = put((char)c);
        }
    }
    if (!ok) {
      if (n) out[0] = 0;
      return false;
    }
  }
  if (n == 0) return false;
  out[k] = 0;
  return true;
}

namespace {

// Skips a JSON value starting at p (string, number, literal, object or array).
const char* skipValue(const char* p) {
  if (*p == '"') {
    for (p++; *p && *p != '"'; p++)
      if (*p == '\\' && p[1]) p++;
    return *p ? p + 1 : p;
  }
  if (*p == '{' || *p == '[') {
    int depth = 0;
    for (; *p; p++) {
      if (*p == '"') {
        p = skipValue(p) - 1;
        continue;
      }
      if (*p == '{' || *p == '[') depth++;
      if (*p == '}' || *p == ']') {
        if (--depth == 0) return p + 1;
      }
    }
    return p;
  }
  while (*p && *p != ',' && *p != '}' && *p != ']') p++;
  return p;
}

const char* ws(const char* p) {
  while (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t') p++;
  return p;
}

// Points at the value of a top-level key, or nullptr.
const char* find(const char* obj, const char* key) {
  const char* p = ws(obj);
  if (*p != '{') return nullptr;
  p = ws(p + 1);
  size_t kl = strlen(key);
  while (*p == '"') {
    const char* ks = p + 1;
    const char* ke = skipValue(p) - 1;  // closing quote
    p = ws(ke + 1);
    if (*p != ':') return nullptr;
    p = ws(p + 1);
    if ((size_t)(ke - ks) == kl && !strncmp(ks, key, kl)) return p;
    p = ws(skipValue(p));
    if (*p != ',') return nullptr;
    p = ws(p + 1);
  }
  return nullptr;
}

int hex(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return -1;
}

}  // namespace

bool jsonString(const char* obj, const char* key, char* out, size_t n) {
  const char* p = find(obj, key);
  if (!p || *p != '"' || n == 0) return false;
  size_t k = 0;
  for (p++; *p && *p != '"'; p++) {
    char buf[4];
    size_t len = 1;
    buf[0] = *p;
    if (*p == '\\') {
      p++;
      switch (*p) {
        case 'n': buf[0] = '\n'; break;
        case 't': buf[0] = '\t'; break;
        case 'r': buf[0] = '\r'; break;
        case 'b': buf[0] = '\b'; break;
        case 'f': buf[0] = '\f'; break;
        case 'u': {
          unsigned cp = 0;
          for (int i = 1; i <= 4; i++) {
            int h = hex(p[i]);
            if (h < 0) return false;
            cp = cp * 16 + h;
          }
          p += 4;
          if (cp < 0x80) {
            buf[0] = (char)cp;
          } else if (cp < 0x800) {
            buf[0] = (char)(0xC0 | (cp >> 6));
            buf[1] = (char)(0x80 | (cp & 0x3F));
            len = 2;
          } else {  // surrogate pairs come out as two 3-byte sequences: fine for a screen
            buf[0] = (char)(0xE0 | (cp >> 12));
            buf[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
            buf[2] = (char)(0x80 | (cp & 0x3F));
            len = 3;
          }
          break;
        }
        case 0: return false;
        default: buf[0] = *p;  // \" \\ \/
      }
    }
    if (k + len >= n) return false;
    memcpy(out + k, buf, len);
    k += len;
  }
  if (*p != '"') return false;
  out[k] = 0;
  return true;
}

bool jsonBool(const char* obj, const char* key, bool* v) {
  const char* p = find(obj, key);
  if (!p) return false;
  if (!strncmp(p, "true", 4)) {
    *v = true;
    return true;
  }
  if (!strncmp(p, "false", 5)) {
    *v = false;
    return true;
  }
  return false;
}

}  // namespace screen
