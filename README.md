# Old Eyes for Pebble

Old Eyes is a native Pebble watchface.

- **Version:** 5.7.0 (`versionCode` 9)
- **UUID:** `08b167d3-ac8d-4481-9b56-32ed7643db90`
- **SDK:** Pebble SDK 3
- **Platforms:** aplite, basalt, chalk, diorite, emery, flint, gabbro
- **Capabilities:** Health; no settings page

## Watchface

- Shows 24-hour time without a leading zero, date as `DD-MMM-YYYY`, steps
  where `PBL_HEALTH` is available, and battery status (`CHRG` or percentage).
- Shows a minute progress line that advances to each minute tick. At `:00` no
  progress is drawn; at `:59` it ends at the 59-minute tick, leaving a 6-degree
  gap to 12 o'clock.
- Displays 60 radial ticks. Every fifth tick marks a five-minute position.
  Rectangular faces shorten the inward end of those long ticks by 1 px; round
  faces retain their existing tick geometry.
- Uses a day/night palette. Until sunrise/sunset arrive from the phone, the
  fallback is night from 19:00 through 06:59 and day from 07:00 through 18:59.
- A tap opens the weather overlay immediately during daytime and after a
  2-second delay at night. The overlay lasts 5 seconds and shows temperature,
  description, AQI, and place when available.

## Phone companion and data

`src/pkjs/index.js` gets a low-accuracy phone location, falling back to IP
geolocation. It retrieves weather, daily sunrise/sunset, and US AQI from
Open-Meteo, and reverse-geocodes place names with BigDataCloud. Refreshes run
every 30 minutes; failures use exponential retry backoff from 1 to 30 minutes.
The companion can send a cached snapshot when requests fail.

The phone sends one combined message using numeric AppMessage IDs. Keep
`package.json` message keys in this order:

| ID | Field | Value |
|---:|---|---|
| 10000 | sunrise | Epoch seconds |
| 10001 | sunset | Epoch seconds |
| 10002 | weather temperature | `T:` + temperature |
| 10003 | weather description | `D:` + description |
| 10004 | place name | `L:` + place |
| 10005 | weather AQI | `A:` + AQI |

The request key was removed. If the key order changes, update both the phone
sender and watch receiver. The watch has a 512-byte AppMessage inbox and no
outbox.

## Power and redraw

The watch redraws on minute changes, incoming phone data, and battery-state
changes. Quiet time and the weather overlay suppress unnecessary redraws;
repeated battery redraws are skipped while charging. Plug/unplug transitions
update the battery label when redraws are allowed.

## Build and upload

Build and upload through CloudPebble. The project does not include a local
Pebble SDK/CLI. Upload `src/main.c` for watchface changes and
`src/pkjs/index.js` for companion changes. Update `appinfo.json` and
`package.json` when version metadata or message keys change.

For platform layout measurements and implementation details, see
[`_OpenCode_understanding.txt`](_OpenCode_understanding.txt).
