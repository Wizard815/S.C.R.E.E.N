#include "tabs.h"

namespace screen {

const char* tabName(Tab t) {
  switch (t) {
    case Tab::Drive: return "Drive";
    case Tab::Codes: return "Codes";
    case Tab::Truck: return "Truck";
    case Tab::Fob: return "Fob";
    case Tab::Cams: return "Cams";
    case Tab::Camp: return "Camp";
    case Tab::AskFaith: return "Ask FAITH";
    case Tab::Settings: return "Settings";
    default: return "";
  }
}

bool tabShown(Tab t, const Mods& m) {
  switch (t) {
    case Tab::Fob: return m.fob;
    case Tab::Cams: return m.cams;
    case Tab::Camp: return m.camp;
    case Tab::AskFaith: return m.brain;
    case Tab::Count: return false;
    default: return true;
  }
}

int shownTabs(const Mods& m, Tab* out, int max) {
  int n = 0;
  for (uint8_t i = 0; i < (uint8_t)Tab::Count && n < max; i++)
    if (tabShown((Tab)i, m)) out[n++] = (Tab)i;
  return n;
}

}  // namespace screen
