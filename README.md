# ESPBasics

[![Arduino Library Manager](https://www.ardu-badge.com/badge/ESPBasics.svg)](https://downloads.arduino.cc/libraries/logs/github.com/ShashankJangid/ESPBasics/)
[![CI](https://github.com/ShashankJangid/ESPBasics/actions/workflows/ci.yml/badge.svg)](https://github.com/ShashankJangid/ESPBasics/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/ShashankJangid/ESPBasics)](https://github.com/ShashankJangid/ESPBasics/releases/latest)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

Zero-dependency modular utility suite for **ESP32** and **ESP8266** boards, built for the Arduino IDE Library Manager.

Include `<ESPBasics.h>` for everything, or include only the modules you need to keep builds small.

## Modules

| Header | Interface | Description |
| --- | --- | --- |
| `ESPBasicsWiFi.h` | `ESPBasicsWiFi` | Non-blocking STA auto-reconnect + AP captive portal with scan, save, and custom parameters |
| `ESPBasicsStorage.h` | `ESPBasicsStorage` | Persistent key-value config (`Preferences` on ESP32, `LittleFS` on ESP8266) |
| `ESPBasicsOTA.h` | `ESPBasicsOTA` | `ArduinoOTA` wrapper + browser `/update` firmware upload route |
| `ESPBasicsWeb.h` | `ESPBasicsWeb` | CORS headers, JSON/HTML escaping, query args, `/health` endpoint |
| `ESPBasicsNTP.h` | `ESPBasicsNTP` | SNTP time sync with POSIX TZ / UTC offset and formatted time helpers |
| `ESPBasicsMDNS.h` | `ESPBasicsMDNS` | `.local` mDNS responder with service & TXT record helpers |
| `ESPBasicsHTTP.h` | `ESPBasicsHTTP` | Lightweight `http://` GET/POST JSON & form client with Bearer auth |
| `ESPBasicsTimer.h` | `ESPBasicsTimer` | Rollover-safe `millis()` scheduler (`every`, `once`, `pause`, `resume`, `cancel`) |
| `ESPBasicsGPIO.h` | `ESPBasicsButton`, `ESPBasicsLed` | Debounced button (click/double-click/long-press) and non-blocking LED blinker |
| `ESPBasicsLog.h` | `ESPBasicsLog` | Leveled `Serial` logger (`ERROR`, `WARN`, `INFO`, `DEBUG`) with tag and timestamp |
| `ESPBasicsSystem.h` | `ESPBasicsSystem` | Chip model/ID, flash size, free heap, RSSI, uptime, reset reason, deep sleep |

## Supported Targets

- **ESP32 family (`arduino-esp32` 3.x / 4.x):** ESP32, ESP32-S2, ESP32-S3, ESP32-C3, ESP32-C6 (ESP32-H2 compiles all non-WiFi modules via `ESP_BASICS_HAS_WIFI`)
- **ESP8266 (`esp8266` 3.x):** NodeMCU, Wemos D1 mini, ESP-12E/F, etc.

## Installation

### Arduino IDE Library Manager
1. Open Arduino IDE → **Tools → Manage Libraries...**
2. Search for **ESPBasics**
3. Click **Install**

### Manual (Git / ZIP)
Download the latest release ZIP from GitHub and install via **Sketch → Include Library → Add .ZIP Library...**.

## Quick Start

```cpp
#include <ESPBasics.h>

ESPBasicsWiFi wifi;
ESPBasicsTimer timer;

void setup() {
  Serial.begin(115200);
  wifi.addParam("node", "Node Name", "esp-node");
  wifi.begin("ESPBasics-Setup");
  timer.every(5000, []() {
    ESPBasicsLog::info("SYS", "Heap: %lu", (unsigned long)ESPBasicsSystem::freeHeap());
  });
}

void loop() {
  wifi.loop();
  timer.update();
}
```

## Notes

- **Captive Portal:** Runs `WIFI_AP` only while active so phones stay connected without channel hopping. If saved credentials exist and `portalTimeoutMs` (default `180000` ms, `0` = stay open) expires, it retries STA automatically.
- **ESP8266 `LittleFS`:** `ESPBasicsStorage::begin(ns, autoFormat)` defaults `autoFormat` to `false` so existing user files on `LittleFS` are never silently wiped.
- **Name length limits:** Keep storage namespaces ≤ 12 chars on ESP8266 (`LittleFS` filename limit) and ≤ 15 chars on ESP32 (`Preferences` NVS limit). Keep `addParam` keys ≤ 13 chars because `ESPBasicsWiFi` stores them with a `p_` prefix.

## License

MIT — see [LICENSE](LICENSE).
