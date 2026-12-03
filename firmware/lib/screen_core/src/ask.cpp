#include "ask.h"

#include <stdio.h>
#include <string.h>

#include "json_mini.h"

namespace screen {

bool askBody(const char* q, const char* conv, char* out, size_t n) {
  while (*q == ' ' || *q == '\n') q++;
  size_t len = strlen(q);
  if (len == 0 || len > kAskMax) return false;
  char eq[kAskMax * 6 + 1];
  if (!jsonEscape(q, eq, sizeof eq)) return false;
  char ec[64] = "";
  if (conv && *conv && !jsonEscape(conv, ec, sizeof ec)) return false;
  int w = *ec ? snprintf(out, n, "{\"text\":\"%s\",\"from\":\"screen\",\"conv\":\"%s\"}", eq, ec)
              : snprintf(out, n, "{\"text\":\"%s\",\"from\":\"screen\"}", eq);
  return w > 0 && (size_t)w < n;
}

static void say(AskReply& r, AskResult res, const char* words) {
  r.result = res;
  snprintf(r.text, sizeof r.text, "%s", words);
}

void parseAskReply(int status, const char* body, AskReply& r) {
  r = AskReply();
  if (status <= 0) {
    say(r, AskResult::NetError, "Atlas isn't answering. Check the screen is on the truck Wi-Fi.");
    return;
  }
  if (!body) body = "";
  if (status == 200) {
    bool ok = false;
    if (!jsonString(body, "text", r.text, sizeof r.text)) {
      say(r, AskResult::BadReply, "Atlas sent an answer the screen can't read.");
      return;
    }
    jsonString(body, "brain", r.brain, sizeof r.brain);
    jsonString(body, "heard", r.heard, sizeof r.heard);
    r.result = (jsonBool(body, "ok", &ok) && !ok) ? AskResult::NoBrain : AskResult::Answered;
    return;
  }
  char err[kAnswerMax];
  bool have = jsonString(body, "error", err, sizeof err);
  if (status == 503) {
    say(r, AskResult::NoBrain, have ? err : "No brain right now: home can't be reached and no phone is answering.");
  } else if (status == 401 || status == 403) {
    say(r, AskResult::Refused, "Atlas didn't accept the screen's key. Pair it again (Settings, Pair with Atlas).");
  } else {
    char w[64];
    snprintf(w, sizeof w, "Atlas said %d.", status);
    say(r, AskResult::BadReply, have ? err : w);
  }
}

const char* brainWords(const char* b) {
  if (!strcmp(b, "home")) return "FAITH at home answered";
  if (!strcmp(b, "phone")) return "Your phone answered (offline brain)";
  if (!strcmp(b, "cloud")) return "Cloud answered (used 4G data)";
  return "";
}

}  // namespace screen
