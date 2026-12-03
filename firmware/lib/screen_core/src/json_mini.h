// Just enough JSON for S.C.R.E.E.N's core logic to be tested on a PC with
// no libraries: escape a string, and pull one top-level string, number or
// bool out of a small reply. The firmware uses ArduinoJson for the rest.
#pragma once
#include <stddef.h>

namespace screen {

// Writes s as a JSON string body (no quotes) into out. False if it didn't fit.
bool jsonEscape(const char* s, char* out, size_t n);

// The string value of "key" at the top level of obj, unescaped (\uXXXX
// becomes UTF-8). False if missing, not a string, or too long for out.
bool jsonString(const char* obj, const char* key, char* out, size_t n);

// The bool value of "key". False if missing or not a bool; *v is set when found.
bool jsonBool(const char* obj, const char* key, bool* v);

}  // namespace screen
