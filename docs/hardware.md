# Hardware

Not bought yet. **Ask before buying.** All three are ESP32-S3 with PSRAM and
a capacitive touch RGB panel, and all run Arduino and LVGL. Prices and
specs are from memory: check the listing before ordering.

| Board | Screen | About | Notes |
| --- | --- | --- | --- |
| Waveshare ESP32-S3-Touch-LCD-4.3 | 4.3", 800x480 | $35 | CAN transceiver and RS485 on board, 7 to 36 V input: can read the truck's CAN later |
| Elecrow CrowPanel 7.0" ESP32-S3 | 7", 800x480 | $40 | biggest, easy to read; needs a 5 V feed |
| Sunton ESP32-8048S043 | 4.3", 800x480 | $25 | cheapest; plain 5 V USB |

Recommended: the Waveshare 4.3" for its 7 to 36 V input (no extra buck) and
its CAN port.

## Also needed

- An I2S MEMS mic (INMP441, about $3) and a small speaker with an I2S amp
  (MAX98357A, about $4) for voice.
- A dash or vent mount, and a switched 12 V feed with a 2 A fuse.

## Pins

Set once the board is picked. Mic and amp take 3 pins each on I2S; the board
docs list what's free.
