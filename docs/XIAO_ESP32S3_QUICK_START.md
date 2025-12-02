# Seeed XIAO ESP32S3 Quick Start Guide

## Overview

This guide provides a complete setup template for new projects using the Seeed Studio XIAO ESP32S3 board. Copy and adapt these configurations for your own projects.

## Why XIAO ESP32S3?

### Advantages
- ✅ **External Antenna Support** - U.FL connector for extended WiFi range
- ✅ **Compact Size** - 21mm x 17.5mm footprint
- ✅ **8MB Flash** - Ample space for OTA, filesystem, dual app partitions
- ✅ **2MB PSRAM** - Additional memory for complex applications
- ✅ **USB-C Native** - Built-in USB CDC for debugging
- ✅ **ESP32-S3 Core** - Dual-core 240MHz with WiFi and BLE

### Use Cases
- Industrial WiFi applications requiring extended range
- Space-constrained installations
- Applications needing large filesystem or memory
- Projects requiring reliable OTA updates

## PlatformIO Configuration

### Minimal Working Configuration

```ini
[env:xiao_esp32s3]
platform = espressif32
board = seeed_xiao_esp32s3
framework = arduino
board_build.mcu = esp32s3
board_build.f_cpu = 240000000L
board_build.psram = enabled
upload_speed = 921600
monitor_speed = 115200
monitor_filters = esp32_exception_decoder

build_flags = 
    -DESP32_S3
    -DESP32
    -std=c++14
    -DARDUINO_USB_CDC_ON_BOOT=1
    -DARDUINO_USB_MODE=1
    -DBOARD_HAS_PSRAM
```

### Complete Production Configuration

```ini
[env:xiao_esp32s3]
platform = espressif32
board = seeed_xiao_esp32s3
framework = arduino
board_build.mcu = esp32s3
board_build.f_cpu = 240000000L
board_build.psram = enabled
board_build.partitions = partitions.csv
board_build.filesystem = littlefs
upload_protocol = esptool
upload_speed = 921600
monitor_speed = 115200
monitor_filters = esp32_exception_decoder, time

build_flags = 
    -DESP32_S3
    -DESP32
    -std=c++14
    -DARDUINO_USB_CDC_ON_BOOT=1
    -DARDUINO_USB_MODE=1
    -DBOARD_HAS_PSRAM
    -DCORE_DEBUG_LEVEL=3
    -DDEBUG_ESP_PORT=Serial
    -DDEBUG_ESP_CORE

lib_deps =
    https://github.com/me-no-dev/AsyncTCP.git
    https://github.com/me-no-dev/ESPAsyncWebServer.git
    khoih-prog/ESPAsync_WiFiManager@^1.15.1
    bblanchon/ArduinoJson
```

## Minimal Working Sketch

### Basic Blink Test

```cpp
#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(2000);  // USB CDC initialization delay
  
  Serial.println("XIAO ESP32S3 Starting...");
  Serial.printf("CPU: %d MHz\n", getCpuFrequencyMhz());
  Serial.printf("Free Heap: %d\n", ESP.getFreeHeap());
  Serial.printf("PSRAM: %d\n", ESP.getFreePsram());
  
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.println("ON");
  delay(500);
  
  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("OFF");
  delay(500);
}
```

### WiFi + Web Server Template

```cpp
#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Preferences.h>
#include "esp_wifi.h"

const char* AP_SSID = "MyDeviceConfig";

AsyncWebServer* server = nullptr;

void setup() {
  Serial.begin(115200);
  delay(2000);  // USB CDC delay
  
  // Check for stored WiFi credentials
  wifi_config_t wifi_config;
  String storedSSID = "";
  if (esp_wifi_get_config(WIFI_IF_STA, &wifi_config) == ESP_OK) {
    storedSSID = String((char*)wifi_config.sta.ssid);
  }
  
  // Create web server
  server = new AsyncWebServer(80);
  
  // Basic route
  server->on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", "Hello from XIAO ESP32S3!");
  });
  
  server->begin();
  Serial.println("Server started");
}

void loop() {
  yield();  // Prevent watchdog
}
```

## Critical Setup Requirements

### 1. USB CDC Serial Initialization

**MANDATORY:** Always include USB CDC delay

```cpp
Serial.begin(115200);

#if defined(DEBUG)
  delay(5000);  // Development: catch serial monitor
#else
  delay(1000);  // Production: fast boot
#endif

while (!Serial && millis() < 10000) {
  delay(100);
}
```

### 2. Deferred Global Object Construction

**MANDATORY:** Don't create complex objects globally

```cpp
// ❌ BAD - Will crash
AsyncWebServer server(80);

// ✅ GOOD - Create in setup()
AsyncWebServer* server = nullptr;
// In setup():
server = new AsyncWebServer(80);
```

### 3. LittleFS Mount

```cpp
if (!LittleFS.begin(true)) {  // true = auto-format
  Serial.println("LittleFS mount failed");
  // Continue anyway - graceful degradation
}
```

### 4. Partition Table

Create `partitions.csv`:

```csv
# Name,   Type, SubType, Offset,   Size,      Flags
nvs,      data, nvs,     0x9000,   0x5000,
otadata,  data, ota,     0xe000,   0x2000,
app0,     app,  ota_0,   0x10000,  0x160000,
app1,     app,  ota_1,   0x170000, 0x160000,
spiffs,   data, spiffs,  0x2d0000, 0x110000,
```

**Key Points:**
- Label must be "spiffs" (not "littlefs") for LittleFS compatibility
- Dual OTA partitions for safe updates
- Filesystem partition for web files

## Upload Procedure

### ⚠️ CRITICAL: Boot Mode Required

The XIAO ESP32S3 **ALWAYS** requires manual boot mode entry:

1. **Disconnect** USB-C cable
2. **Hold down** BOOT button
3. **Connect** USB-C while holding BOOT
4. **Press and release** RESET while holding BOOT
5. **Release** BOOT button
6. **Immediately run:**
   ```bash
   pio run -e xiao_esp32s3 -t upload
   ```

### Commands

```bash
# Build
pio run -e xiao_esp32s3

# Upload (after boot mode)
pio run -e xiao_esp32s3 -t upload

# Upload filesystem
pio run -e xiao_esp32s3 -t uploadfs

# Monitor serial
pio device monitor -e xiao_esp32s3

# Erase flash
pio run -e xiao_esp32s3 -t erase
```

## GPIO Pin Reference

| Pin | GPIO | Function | Notes |
|-----|------|----------|-------|
| D0/A0 | 6 | GPIO, ADC | Can be used for SoftwareSerial TX |
| D1/A1 | 7 | GPIO, ADC | Can be used for SoftwareSerial RX |
| D2/A2 | 8 | GPIO, ADC | |
| D3/A3 | 9 | GPIO, ADC | |
| D4/A4 | 10 | GPIO, ADC | |
| D5/A5 | 3 | GPIO, ADC | |
| D6/A6 | 4 | GPIO, ADC | |
| D7/A7 | 5 | GPIO, ADC | |
| D8/A8 | 2 | GPIO, ADC | |
| D9/A9 | 1 | GPIO, ADC | |
| D10 | 0 | GPIO | Boot button (use carefully) |

**Note:** GPIO 6 and 7 are commonly used for SoftwareSerial/UART communication.

## Common Patterns

### WiFi Credential Detection

```cpp
#include "esp_wifi.h"

wifi_config_t wifi_config;
if (esp_wifi_get_config(WIFI_IF_STA, &wifi_config) == ESP_OK) {
  String ssid = String((char*)wifi_config.sta.ssid);
  if (ssid.length() > 0) {
    Serial.print("Stored SSID: ");
    Serial.println(ssid);
  }
}
```

### NVS Storage (Preferences)

```cpp
#include <Preferences.h>

Preferences prefs;
prefs.begin("mynamespace", false);  // false = read-write
prefs.putString("key", "value");
String value = prefs.getString("key", "default");
prefs.end();
```

### Non-Blocking WiFi Connection

```cpp
#include <ESPAsync_WiFiManager.h>

AsyncWebServer server(80);
AsyncDNSServer dns;
ESPAsync_WiFiManager wifiManager(&server, &dns);

wifiManager.setConnectTimeout(10);
bool connected = wifiManager.autoConnect("MyAP");
```

### SoftwareSerial Setup

```cpp
#include <SoftwareSerial.h>

#define RX_PIN 7
#define TX_PIN 6

SoftwareSerial mySerial;
mySerial.begin(9600, SWSERIAL_8N1, RX_PIN, TX_PIN, false);
```

## Troubleshooting

### No Serial Output

**Symptoms:** Upload succeeds but no serial output

**Solutions:**
1. Press RESET button after upload
2. Increase USB CDC delay to 5-10 seconds
3. Try different USB cable (data-capable)
4. Use USB 2.0 port instead of 3.0

### Upload Fails

**Symptoms:** "Connecting..." timeout

**Solutions:**
1. Verify boot mode sequence completed
2. Try slower upload speed: `upload_speed = 460800`
3. Check Windows Device Manager for COM port
4. Try different USB port

### Boot Loop

**Symptoms:** Continuous resets

**Solutions:**
1. Check for global object constructors (defer to setup())
2. Verify USB CDC delay is present
3. Check LittleFS mount (shouldn't return early on failure)
4. Add `yield()` in loop()

### WiFi Connection Issues

**Solutions:**
1. Use external antenna (U.FL connector)
2. Check WiFi credentials are stored correctly
3. Verify 2.4GHz network (ESP32 doesn't support 5GHz)
4. Check signal strength (RSSI)

## Project Template Structure

```
my_project/
├── platformio.ini          # Build configuration
├── partitions.csv           # Partition table
├── src/
│   └── main.cpp            # Main firmware
├── data/                    # Filesystem files
│   ├── index.html
│   └── assets/
└── .gitignore              # Exclude .pio, libraries
```

## Library Recommendations

### Essential Libraries
- **AsyncTCP** - Non-blocking TCP (ESP32)
- **ESPAsyncWebServer** - Async web server
- **ESPAsync_WiFiManager** - WiFi configuration portal
- **ArduinoJson** - JSON handling
- **LittleFS** - Filesystem (built-in)

### Optional Libraries
- **TaskScheduler** - Non-blocking task scheduling
- **ArduinoOTA** - Over-the-air updates
- **EspSoftwareSerial** - Software serial communication

## Performance Benchmarks

### Boot Times
- **Minimal sketch:** ~2-3 seconds
- **WiFi + Web server:** ~8-10 seconds (debug)
- **WiFi + Web server:** ~3-4 seconds (production)

### Memory Usage
- **Free Heap:** ~250KB typical
- **PSRAM Free:** ~8MB available
- **Flash Used:** ~1-2MB (firmware + filesystem)

### WiFi Performance
- **Connection time:** 2-5 seconds (cached credentials)
- **Web response:** <100ms (async server)
- **OTA update:** ~30 seconds (wireless)

## Best Practices

### 1. Always Defer Complex Objects
```cpp
// Create in setup(), not globally
AsyncWebServer* server = nullptr;
```

### 2. Handle USB CDC Timing
```cpp
// Always include delay for ESP32-S3
delay(1000);  // or 5000 for development
```

### 3. Graceful Error Handling
```cpp
// Don't return early on non-critical failures
if (!LittleFS.begin(true)) {
  // Log error but continue
}
```

### 4. Use NVS for Small Data
```cpp
// Better than LittleFS for small config data
Preferences prefs;
prefs.begin("config", false);
```

### 5. Non-Blocking Operations
```cpp
// Use async libraries
// Add yield() in loops
// Avoid delay() in main loop
```

## Quick Reference Commands

```bash
# First-time setup
pio run -e xiao_esp32s3 -t erase
pio run -e xiao_esp32s3 -t upload
pio run -e xiao_esp32s3 -t uploadfs

# Development workflow
pio run -e xiao_esp32s3 -t upload
pio device monitor -e xiao_esp32s3

# Check COM port
pio device list

# Clean build
pio run -e xiao_esp32s3 -t clean
```

## Example: Complete Minimal Project

### platformio.ini
```ini
[env:xiao_esp32s3]
platform = espressif32
board = seeed_xiao_esp32s3
framework = arduino
board_build.mcu = esp32s3
board_build.f_cpu = 240000000L
board_build.psram = enabled
upload_speed = 921600
monitor_speed = 115200
monitor_filters = esp32_exception_decoder

build_flags = 
    -DESP32_S3
    -DARDUINO_USB_CDC_ON_BOOT=1
    -DARDUINO_USB_MODE=1
    -DBOARD_HAS_PSRAM
```

### src/main.cpp
```cpp
#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println("XIAO ESP32S3 Ready!");
  Serial.printf("CPU: %d MHz\n", getCpuFrequencyMhz());
  Serial.printf("Heap: %d\n", ESP.getFreeHeap());
  Serial.printf("PSRAM: %d\n", ESP.getFreePsram());
}

void loop() {
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 1000) {
    Serial.printf("Uptime: %lu seconds\n", millis() / 1000);
    lastPrint = millis();
  }
  delay(10);
  yield();
}
```

## Next Steps

1. **Start with minimal sketch** - Verify hardware works
2. **Add WiFi** - Test connection and credentials
3. **Add web server** - Test HTTP routes
4. **Add filesystem** - Upload web files
5. **Add features** - Extend as needed

## Resources

- [Seeed XIAO ESP32S3 Wiki](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/)
- [ESP32-S3 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf)
- [PlatformIO ESP32 Platform](https://docs.platformio.org/en/latest/platforms/espressif32.html)

---

*Template based on PowerLinkESP v2.0-RC1 - Adapt for your project needs*

