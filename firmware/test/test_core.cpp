// Host tests for screen_core: make -C firmware test (needs g++ only).
#include <stdio.h>
#include <string.h>

#include <string>
#include <vector>

#include "../lib/screen_core/src/ask.h"
#include "../lib/screen_core/src/json_mini.h"
#include "../lib/screen_core/src/tabs.h"
#include "../lib/screen_core/src/wrap.h"

using namespace screen;

static int fails = 0;
#define CHECK(c)                                                 \
  do {                                                           \
    if (!(c)) {                                                  \
      fprintf(stderr, "%s:%d: CHECK(%s) failed\n", __FILE__, __LINE__, #c); \
      fails++;                                                   \
    }                                                            \
  } while (0)
#define CHECK_STR(a, b) CHECK(std::string(a) == std::string(b))

static void testEscape() {
  char out[64];
  CHECK(jsonEscape("say \"hi\"\n\\", out, sizeof out));
  CHECK_STR(out, "say \\\"hi\\\"\\n\\\\");
  CHECK(jsonEscape("\x01", out, sizeof out));
  CHECK_STR(out, "\\u0001");
  char tiny[4];
  CHECK(!jsonEscape("toolong", tiny, sizeof tiny));
}

static void testJsonString() {
  char out[64];
  const char* j = "{\"a\":{\"text\":\"inner\"},\"list\":[1,\"x\"],\"text\":\"Coolant is 205 \\u00b0F\",\"ok\":true}";
  CHECK(jsonString(j, "text", out, sizeof out));
  CHECK_STR(out, "Coolant is 205 \xc2\xb0" "F");  // top level, not the nested one
  bool ok = false;
  CHECK(jsonBool(j, "ok", &ok) && ok);
  CHECK(!jsonString(j, "missing", out, sizeof out));
  CHECK(!jsonString(j, "ok", out, sizeof out));  // not a string
  CHECK(!jsonString("not json", "text", out, sizeof out));
}

static void testAskBody() {
  char out[256];
  CHECK(askBody("engine temp?", "c1", out, sizeof out));
  CHECK_STR(out, "{\"text\":\"engine temp?\",\"from\":\"screen\",\"conv\":\"c1\"}");
  CHECK(askBody("  hi", "", out, sizeof out));
  CHECK_STR(out, "{\"text\":\"hi\",\"from\":\"screen\"}");
  CHECK(!askBody("   ", "", out, sizeof out));
  std::string big(kAskMax + 1, 'a');
  CHECK(!askBody(big.c_str(), "", out, sizeof out));
}

static void testAskReply() {
  AskReply r;
  parseAskReply(200, "{\"text\":\"Coolant is 92 C.\",\"brain\":\"home\",\"ok\":true}", r);
  CHECK(r.result == AskResult::Answered);
  CHECK_STR(r.text, "Coolant is 92 C.");
  CHECK_STR(brainWords(r.brain), "FAITH at home answered");

  parseAskReply(503, "{\"error\":\"No brain right now: turn on Offline truck brain in the DASH app.\"}", r);
  CHECK(r.result == AskResult::NoBrain);
  CHECK(strstr(r.text, "Offline truck brain") != nullptr);

  parseAskReply(403, "{\"error\":\"x\"}", r);
  CHECK(r.result == AskResult::Refused);
  CHECK(strstr(r.text, "Pair it again") != nullptr);

  parseAskReply(-1, nullptr, r);
  CHECK(r.result == AskResult::NetError);

  parseAskReply(200, "<html>", r);
  CHECK(r.result == AskResult::BadReply);

  parseAskReply(500, "", r);
  CHECK(r.result == AskResult::BadReply);
  CHECK_STR(r.text, "Atlas said 500.");
}

static void testTabs() {
  Mods m;
  Tab t[8];
  int n = shownTabs(m, t, 8);
  CHECK(n == 5);  // Drive, Codes, Truck, Ask FAITH, Settings
  CHECK(t[3] == Tab::AskFaith);
  m.fob = m.cams = m.camp = true;
  CHECK(shownTabs(m, t, 8) == 8);
  m.brain = false;
  CHECK(!tabShown(Tab::AskFaith, m));
  CHECK_STR(tabName(Tab::AskFaith), "Ask FAITH");
}

static void testWrap() {
  std::vector<std::string> lines;
  auto add = [&](const char* s, size_t n) { lines.emplace_back(s, n); };
  int n = wrapText("Coolant is 205 F and climbing slowly.", 12, add);
  CHECK(n == (int)lines.size());
  CHECK(lines.size() == 4);
  CHECK_STR(lines[0], "Coolant is");
  for (auto& l : lines) CHECK(utf8Len(l.data(), l.size()) <= 12);
  lines.clear();
  wrapText("abcdefghij", 4, add);  // no spaces: hard breaks
  CHECK(lines.size() == 3 && lines[2] == "ij");
  lines.clear();
  wrapText("\xc2\xb0\xc2\xb0\xc2\xb0", 2, add);  // UTF-8 counts as one each
  CHECK(lines.size() == 2);
  lines.clear();
  wrapText("one\ntwo", 20, add);
  CHECK(lines.size() == 2 && lines[1] == "two");
}

int main() {
  testEscape();
  testJsonString();
  testAskBody();
  testAskReply();
  testTabs();
  testWrap();
  if (fails) {
    fprintf(stderr, "%d checks failed\n", fails);
    return 1;
  }
  printf("screen_core: all checks passed\n");
  return 0;
}
