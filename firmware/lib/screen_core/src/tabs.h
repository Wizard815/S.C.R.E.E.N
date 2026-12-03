// The screen's tabs and which show. A tab whose mod isn't on is hidden, not
// greyed out, so the bar stays short.
#pragma once
#include <stdint.h>

namespace screen {

enum class Tab : uint8_t { Drive, Codes, Truck, Fob, Cams, Camp, AskFaith, Settings, Count };

struct Mods {
  bool fob = false;    // a fob wired to Lil_Guy
  bool cams = false;   // trail or sentry cams
  bool camp = false;   // water, lights, house power
  bool brain = true;   // Ask FAITH (truckd's /api/ask)
};

const char* tabName(Tab t);
bool tabShown(Tab t, const Mods& m);
// The visible tabs in bar order; returns how many.
int shownTabs(const Mods& m, Tab* out, int max);

}  // namespace screen
