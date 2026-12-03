// Copy to secrets.h (git-ignored) and fill in. Never commit secrets.h.
#pragma once

// The truck network (Big_Mama's hotspot).
#define SCREEN_WIFI_SSID "Atlas"
#define SCREEN_WIFI_PASS ""

// truckd on Big_Mama.
#define SCREEN_TRUCKD_URL "http://10.42.0.1:8080"

// The owner key from pairing (A.T.L.A.S docs/api.md, "Pairing"): press the
// box button, then POST /api/pair {"name": "screen"}. Starts with atl_.
#define SCREEN_OWNER_KEY ""
