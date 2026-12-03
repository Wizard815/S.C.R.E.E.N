# S.C.R.E.E.N

**System Control Readout for Engine, Environment and Navigation**

An ESP32-S3 touchscreen in the dash of the truck. It is DASH's brother: DASH
goes in your pocket, S.C.R.E.E.N stays in the truck. Both read the
[A.T.L.A.S](https://github.com/Wizard815/A.T.L.A.S) truck system.

| Tab | Shows | From |
| --- | --- | --- |
| Drive | speed, coolant, oil, transmission, volts, fuel and range, tilt | Atlas frames (MQTT) |
| Codes | check-engine codes in plain words | Atlas `dtc` frames |
| Truck | The_Juice battery, uplink (home Wi-Fi, LTE, Starlink...), 4G data, sync, weather | Atlas frames, `GET /api/dashboard` |
| Fob | lock, unlock, remote start (start asks to confirm) | `POST /api/cmd/fob` |
| Cams | camera alerts and snapshots | Atlas cams mod |
| Camp | water, lights, house power | Atlas mods |
| **Ask FAITH** | type or say a question; FAITH answers at home, your phone when offline | `POST /api/ask` ([docs/ask-faith.md](docs/ask-faith.md)) |
| Settings | Wi-Fi, pairing, brightness, units | on the screen |

Fob, Cams and Camp show only when that mod is on.

## How it fits

```
S.C.R.E.E.N ──truck Wi-Fi──> Big_Mama (Pi, truckd) ──UART──> Lil_Guy (bridge ESP) ──> fob
     │                            │
     └── MQTT dash/v1/atlas/* ◄───┘ ──home Wi-Fi / LTE──> FAITH, Argos at home
```

- It talks only to truckd on Big_Mama, with an owner key from pairing, the
  same as the DASH phone app. No token for anything else is on the screen.
- It runs no model. Questions go to truckd, which finds a brain.
- It can reuse DASH's `dash_core` library (Atlas frame and code parsing,
  plain C++) once that is on D.A.S.H main.

## Status

Design and a first piece of firmware. Nothing has run on hardware yet, and
the display board isn't bought.

| Part | State |
| --- | --- |
| [docs/design.md](docs/design.md) | tabs, data, what each tab does |
| [docs/ask-faith.md](docs/ask-faith.md) | the Ask FAITH tab, end to end |
| [docs/hardware.md](docs/hardware.md) | board choices (ask before buying) |
| `firmware/lib/screen_core` | Ask FAITH request and reply, tabs, word wrap; host tests pass (`make -C firmware test`) |
| `firmware/src/main.cpp` | Ask FAITH on the USB serial console for any ESP32-S3; not built yet |

## Build

```sh
make -C firmware test                  # core logic on your PC (g++)
cp firmware/include/secrets.example.h firmware/include/secrets.h   # fill in
cd firmware && pio run -t upload && pio device monitor
```

## Related

- [A.T.L.A.S](https://github.com/Wizard815/A.T.L.A.S): the truck system; its
  `docs/api.md` is the API S.C.R.E.E.N uses, and `docs/mods.md` lists it.
- [D.A.S.H](https://github.com/Wizard815/D.A.S.H): the pocket device and phone
  app; the phone answers questions when the truck is offline.
- [F.A.I.T.H](https://github.com/Wizard815/F.A.I.T.H): the family assistant
  that answers at home.

## License

[PolyForm Shield 1.0.0](LICENSE), the same as A.T.L.A.S. Plain English:
[docs/LICENSING.md](docs/LICENSING.md).
