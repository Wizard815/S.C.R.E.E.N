// S.C.R.E.E.N, first step: the Ask FAITH tab on the USB serial console.
// Type a question and press Enter; the screen asks truckd (POST /api/ask),
// which gets FAITH at home, the owner's phone, or the cloud to answer.
// The touch UI comes once the display board is picked (docs/hardware.md);
// it will call the same screen_core functions.
//
// Not yet built or run on hardware.
#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFi.h>

#include "ask.h"
#include "wrap.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#warning "include/secrets.h not found: using secrets.example.h (no owner key)"
#include "secrets.example.h"
#endif

namespace {

char conv[12];
String typed;

void printAnswer(const screen::AskReply& r) {
  screen::wrapText(r.text, 60, [](const char* s, size_t n) { Serial.printf("  %.*s\n", (int)n, s); });
  const char* who = screen::brainWords(r.brain);
  if (*who) Serial.printf("  (%s)\n", who);
}

void ask(const String& q) {
  static char body[screen::kAskMax * 6 + 64];
  if (!screen::askBody(q.c_str(), conv, body, sizeof body)) {
    Serial.println("  Type a question of up to 400 characters.");
    return;
  }
  screen::AskReply r;
  if (WiFi.status() != WL_CONNECTED) {
    screen::parseAskReply(-1, nullptr, r);
    printAnswer(r);
    return;
  }
  HTTPClient http;
  http.setTimeout(screen::kAskTimeoutMs);
  http.begin(String(SCREEN_TRUCKD_URL) + "/api/ask");
  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", String("Bearer ") + SCREEN_OWNER_KEY);
  Serial.println("  asking...");
  int code = http.POST((uint8_t*)body, strlen(body));
  String reply = code > 0 ? http.getString() : String();
  http.end();
  screen::parseAskReply(code, reply.c_str(), r);
  printAnswer(r);
}

}  // namespace

void setup() {
  Serial.begin(115200);
  snprintf(conv, sizeof conv, "s%06lx", (unsigned long)(esp_random() & 0xFFFFFF));
  WiFi.mode(WIFI_STA);
  WiFi.begin(SCREEN_WIFI_SSID, SCREEN_WIFI_PASS);
  Serial.println("S.C.R.E.E.N: Ask FAITH on the serial console. Type a question, then Enter.");
}

void loop() {
  static wl_status_t last = WL_IDLE_STATUS;
  wl_status_t st = WiFi.status();
  if (st != last) {
    last = st;
    Serial.println(st == WL_CONNECTED ? "wifi: on the truck network" : "wifi: looking for the truck network");
  }
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r') continue;
    if (c == '\n') {
      if (typed.length()) {
        Serial.printf("> %s\n", typed.c_str());
        ask(typed);
      }
      typed = "";
    } else if (typed.length() < screen::kAskMax) {
      typed += c;
    }
  }
  delay(5);
}
