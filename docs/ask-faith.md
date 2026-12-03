# Ask FAITH

The tab where you ask a question and get a short answer on the screen.

## The path

S.C.R.E.E.N has no Bluetooth link to the phone, so every question goes
through truckd, which picks the brain (A.T.L.A.S `docs/api.md`, "Offline
brain"):

```
S.C.R.E.E.N ──POST /api/ask──> truckd ──> FAITH at home (brain.home_url)
                                      ──> the owner's phone (DASH app: Argos, Gemma 4 on the phone, cloud if allowed)
                                      ──> cloud (only if brain.cloud_url is set)
```

1. **Home:** when home can be reached (home Wi-Fi, or LTE if
   `brain.home_over_lte` is on), truckd asks FAITH's
   `/v1/chat/completions` with the truck's own FAITH token. FAITH answers with
   what the household view allows; the screen never sees that token.
2. **Phone:** no home, but the DASH app is running Offline truck brain: the
   phone answers with read-only truck tools.
3. **Nobody:** truckd answers 503 and the screen says, in words, what to turn on.

## Request and reply

```http
POST /api/ask
Authorization: Bearer atl_...
{"text": "why is the check engine light on?", "from": "screen", "conv": "s1a2b3c"}
```

```json
{"text": "P0420: the catalytic converter is working below par...", "brain": "home", "ok": true}
```

- `from: "screen"` tells the brain to answer in two short sentences.
- `conv` keeps the last 6 messages for 30 minutes, so "and how far can I
  drive?" works as a follow-up. The screen makes a new one each time it starts
  and when you press New question.
- Voice: hold the mic button, speak, let go. The screen sends a 16 kHz mono
  WAV (2 MB at most, about 60 s) to `POST /api/ask/voice?from=screen&conv=...`;
  the reply adds `heard`, shown above the answer so you can see what it
  understood.

## What the screen shows

| Case | Screen |
| --- | --- |
| Answer | the answer, wrapped, and under it who answered: "FAITH at home answered", "Your phone answered (offline brain)", "Cloud answered (used 4G data)" |
| 503 | truckd's words, such as "No brain right now: ... Turn on Offline truck brain in the DASH app." |
| 401/403 | "Atlas didn't accept the screen's key. Pair it again." |
| No Wi-Fi | "Atlas isn't answering. Check the screen is on the truck Wi-Fi." |

The screen waits up to 65 s (truckd waits up to 60 s for a brain) and shows
"asking..." with a cancel button meanwhile.

## Approvals

FAITH holds risky actions (locks, alarms) for a yes from a person. The
screen doesn't answer those: the approval shows on FAITH's own app and on
DASH. The screen just says "FAITH is waiting for a yes in the FAITH app".

## Code

`firmware/lib/screen_core/src/ask.{h,cpp}`: `askBody` builds the request,
`parseAskReply` reads any reply into words for the screen, `brainWords`
says who answered. Host tests in `firmware/test/test_core.cpp`.
