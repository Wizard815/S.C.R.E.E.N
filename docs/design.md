# Design

S.C.R.E.E.N is a touchscreen that lives in the truck: bigger than DASH, always
powered with the truck, and fixed to the dash. It reads the same Atlas data as
DASH and the phone app, and adds a place to ask FAITH while driving.

## Rules

- **Glanceable while driving.** Big numbers, one thing per tile, 44 px or
  larger touch targets, no typing while moving (Ask FAITH is voice only above
  8 km/h).
- **Truckd is the only door.** The screen holds one owner key (from
  pairing). It never holds FAITH, Argos or cloud keys.
- **Words, not colour alone.** A warning says what's wrong ("Coolant 112 °C:
  pull over"), and colour only backs it up.
- **Works offline.** Everything except Ask FAITH works on the truck Wi-Fi
  with no internet. Ask FAITH falls back to the phone's model.

## Data

| What | How | Notes |
| --- | --- | --- |
| Live readings | MQTT `dash/v1/atlas/#` on Big_Mama (Mosquitto, user `atlas`) | `hi`, `obd`, `dtc`, `pwr`, `gps`, `wx`, `sync`, `att`, `alert` frames (D.A.S.H `docs/mods/atlas-protocol.md`) |
| When MQTT is down | `GET /api/status` every 10 s | the latest of each frame |
| Uplink, 4G data, logs | `GET /api/dashboard` (owner) | every 30 s on the Truck tab |
| Changes | `POST /api/dashboard/act` (owner) | LTE on/off, hotspot, sync now |
| Fob | `POST /api/cmd/fob` with a fresh nonce and `exp` 30 s ahead | start asks "Start the truck?" first |
| Questions | `POST /api/ask`, `POST /api/ask/voice` | [ask-faith.md](ask-faith.md) |

## Power

- Fed from a switched 12 V to 5 V buck (ignition): on with the key, off
  without. It doesn't need to run parked; DASH and the phone cover that.
- Backlight follows the cab light sensor or the headlight wire, so it isn't
  bright at night.

## Pairing

Settings, Pair with Atlas: press the box button, and the screen calls
`POST /api/pair {"name": "screen"}`. It keeps the `atl_` key in NVS
(encrypted flash where the board allows). Removing it on the phone
(`DELETE /api/owners/screen`) locks it out.

## Later

- Wake word on the chip ("Hey FAITH") with the S3's ESP-SR.
- A used Pi 4 as an offline brain in the truck, so voice works with no phone.
- Map tab from the offline maps on Big_Mama's SSD.
