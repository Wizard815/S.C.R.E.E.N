// Ask FAITH: the screen's question tab. S.C.R.E.E.N has no Bluetooth link to
// the phone, so every question goes through truckd, which picks the brain:
// FAITH at home (brain.home_url), the owner's phone, or the cloud if allowed
// (A.T.L.A.S docs/api.md, "Offline brain"). Pure logic: the firmware does
// the HTTP.
#pragma once
#include <stddef.h>

namespace screen {

constexpr size_t kAskMax = 400;      // longest question the screen sends
constexpr size_t kAnswerMax = 1200;  // longest answer it keeps
constexpr unsigned kAskTimeoutMs = 65000;  // truckd waits up to 60 s

// The JSON body for POST /api/ask: {"text":..., "from":"screen", "conv":...}.
// conv may be empty. False if the question is empty or too long.
bool askBody(const char* question, const char* conv, char* out, size_t n);

enum class AskResult { Answered, NoBrain, Refused, BadReply, NetError };

struct AskReply {
  AskResult result = AskResult::NetError;
  char text[kAnswerMax] = "";   // the answer, or what went wrong in plain words
  char brain[16] = "";          // home, phone, cloud
  char heard[160] = "";         // for spoken questions: what the phone heard
};

// Reads truckd's reply. status is the HTTP status, or <= 0 for a network error.
void parseAskReply(int status, const char* body, AskReply& r);

// A short line saying who answered, for under the answer.
const char* brainWords(const char* brain);

}  // namespace screen
