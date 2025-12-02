# PlatformIO Configuration Reference

## Complete Environment Templates

### Template 1: Minimal Development

```ini
[env:xiao_esp32s3_minimal]
platform = espressif32
board = seeed_xiao_esp32s3
framework = arduino
board_build.mcu = esp32s3
board_build.f_cpu = 240000000L
upload_speed = 921600
monitor_speed = 115200
monitor_filters = esp32_exception_decoder

build_flags = 
    -DESP32_S3
    -DARDUINO_USB_CDC_ON_BOOT=1
    -DARDUINO_USB_MODE=1
```

**Use Case:** Hardware validation, basic testing

### Template 2: Full Development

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

**Use Case:** Full development with debugging

### Template 3: Production Build

```ini
[env:xiao_esp32s3_production]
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
monitor_filters = esp32_exception_decoder

build_flags = 
    -DESP32_S3
    -DESP32
    -std=c++14
    -DARDUINO_USB_CDC_ON_BOOT=1
    -DARDUINO_USB_MODE=1
    -DBOARD_HAS_PSRAM
    -UDEBUG
    -DCORE_DEBUG_LEVEL=1
    -Os

lib_deps =
    https://github.com/me-no-dev/AsyncTCP.git
    https://github.com/me-no-dev/ESPAsyncWebServer.git
    khoih-prog/ESPAsync_WiFiManager@^1.15.1
    bblanchon/ArduinoJson
```

**Use Case:** Final deployment (fast boot, minimal logging)

### Template 4: OTA Updates

```ini
[env:xiao_esp32s3_ota]
platform = espressif32
board = seeed_xiao_esp32s3
framework = arduino
board_build.mcu = esp32s3
board_build.f_cpu = 240000000L
board_build.psram = enabled
board_build.partitions = partitions.csv
board_build.filesystem = littlefs
upload_protocol = espota
upload_port = 192.168.1.100  # Update to device IP
monitor_speed = 115200

build_flags = 
    -DESP32_S3
    -DESP32
    -std=c++14
    -DARDUINO_USB_CDC_ON_BOOT=1
    -DARDUINO_USB_MODE=1
    -DBOARD_HAS_PSRAM

lib_deps =
    https://github.com/me-no-dev/AsyncTCP.git
    https://github.com/me-no-dev/ESPAsyncWebServer.git
    khoih-prog/ESPAsync_WiFiManager@^1.15.1
    bblanchon/ArduinoJson
```

**Use Case:** Wireless firmware updates

## Build Flags Explained

### Essential Flags

```ini
-DESP32_S3              # Identify ESP32-S3 chip
-DESP32                  # Generic ESP32 flag (library compatibility)
-std=c++14               # C++14 standard
-DARDUINO_USB_CDC_ON_BOOT=1  # Enable USB serial on boot (CRITICAL)
-DARDUINO_USB_MODE=1     # Set USB to CDC mode
-DBOARD_HAS_PSRAM        # Enable PSRAM optimizations
```

### Debug Flags

```ini
-DCORE_DEBUG_LEVEL=3     # Debug level (0-5, 3=INFO, 5=VERBOSE)
-DDEBUG_ESP_PORT=Serial  # Route debug to Serial
-DDEBUG_ESP_CORE        # Enable core subsystem debug
-DDEBUG_ESP_WIFI        # Enable WiFi debug (optional)
```

### Optimization Flags

```ini
-Os                     # Optimize for size (often faster)
-O0                     # No optimization (debug builds)
-g3                     # Maximum debug info
-ggdb                   # GDB debug format
```

## Partition Table Templates

### Minimal (No OTA)

```csv
# Name,   Type, SubType, Offset,   Size,      Flags
nvs,      data, nvs,     0x9000,   0x5000,
app,      app,  factory, 0x10000,  0x300000,
spiffs,   data, spiffs,  0x310000, 0x4F0000,
```

### Standard (Dual OTA)

```csv
# Name,   Type, SubType, Offset,   Size,      Flags
nvs,      data, nvs,     0x9000,   0x5000,
otadata,  data, ota,     0xe000,   0x2000,
app0,     app,  ota_0,   0x10000,  0x160000,
app1,     app,  ota_1,   0x170000, 0x160000,
spiffs,   data, spiffs,  0x2d0000, 0x110000,
```

### Large Filesystem

```csv
# Name,   Type, SubType, Offset,   Size,      Flags
nvs,      data, nvs,     0x9000,   0x5000,
otadata,  data, ota,     0xe000,   0x2000,
app0,     app,  ota_0,   0x10000,  0x140000,
app1,     app,  ota_1,   0x150000, 0x140000,
spiffs,   data, spiffs,  0x290000, 0x170000,
```

**Note:** Partition label must be "spiffs" (not "littlefs") for LittleFS compatibility.

## Library Dependencies

### Core Networking

```ini
lib_deps =
    https://github.com/me-no-dev/AsyncTCP.git
    https://github.com/me-no-dev/ESPAsyncWebServer.git
```

### WiFi Management

```ini
lib_deps =
    khoih-prog/ESPAsync_WiFiManager@^1.15.1
```

### JSON Handling

```ini
lib_deps =
    bblanchon/ArduinoJson
```

### Task Scheduling

```ini
lib_deps =
    arkhipenko/TaskScheduler@^3.8.5
```

### Software Serial

```ini
lib_deps =
    https://github.com/plerup/espsoftwareserial.git
```

## Monitor Filters

```ini
monitor_filters = 
    esp32_exception_decoder  # Decode crash stack traces
    time                      # Add timestamps
    colorize                 # Color output
    default                  # Default filter
```

## Upload Speed Settings

```ini
# Fast (recommended if stable)
upload_speed = 921600

# Slower (if uploads fail)
upload_speed = 460800

# Very slow (troubleshooting)
upload_speed = 115200
```

## Common Configuration Patterns

### Pattern 1: Development + Production

```ini
[env:dev]
platform = espressif32
board = seeed_xiao_esp32s3
framework = arduino
# ... common settings ...

[env:production]
extends = dev
build_flags = 
    ${dev.build_flags}
    -UDEBUG
    -DCORE_DEBUG_LEVEL=1
    -Os
```

### Pattern 2: Multiple Boards

```ini
[env:xiao_esp32s3]
platform = espressif32
board = seeed_xiao_esp32s3
# ... settings ...

[env:esp8266_d1]
platform = espressif8266
board = d1_mini
# ... different settings ...
```

### Pattern 3: Feature Flags

```ini
[env:with_ota]
build_flags = 
    -DENABLE_OTA=1

[env:without_ota]
build_flags = 
    -DENABLE_OTA=0
```

## .gitignore Template

```gitignore
# PlatformIO
.pio/
.vscode/.browse.c_cpp.db*
.vscode/c_cpp_properties.json
.vscode/launch.json
.vscode/ipch

# Libraries (managed by PlatformIO)
Arduino/libraries/
lib/

# Resources (should be downloaded/built)
resources/

# OS Files
Thumbs.db
.DS_Store
*.lnk
desktop.ini

# Build artifacts
*.bin
*.elf
*.map

# IDE
.idea/
*.swp
*.swo
*~

# Logs
*.log
```

## Build Commands Reference

```bash
# Build
pio run -e xiao_esp32s3

# Clean build
pio run -e xiao_esp32s3 -t clean

# Upload (requires boot mode)
pio run -e xiao_esp32s3 -t upload

# Upload filesystem
pio run -e xiao_esp32s3 -t uploadfs

# Erase flash
pio run -e xiao_esp32s3 -t erase

# Monitor serial
pio device monitor -e xiao_esp32s3

# List devices
pio device list

# Check library versions
pio pkg list

# Update libraries
pio pkg update
```

## Troubleshooting Configuration

### Issue: "No section: 'xiao_esp32s3'"

**Cause:** `extends` keyword parsing issue  
**Solution:** Define environment completely (don't use `extends`)

### Issue: Libraries not found

**Cause:** Library registry issue  
**Solution:** Use GitHub URLs for libraries:
```ini
lib_deps =
    https://github.com/me-no-dev/AsyncTCP.git
```

### Issue: Partition table not found

**Cause:** Wrong path or missing file  
**Solution:** Verify path:
```ini
board_build.partitions = partitions.csv
```

### Issue: Upload speed too fast

**Cause:** USB stability  
**Solution:** Reduce speed:
```ini
upload_speed = 460800  # or 115200
```

## Performance Tuning

### Fast Boot Configuration

```ini
build_flags = 
    -UDEBUG              # Remove debug overhead
    -DCORE_DEBUG_LEVEL=1 # Minimal logging
    -Os                  # Size optimization
```

### Maximum Debug Configuration

```ini
build_flags = 
    -DCORE_DEBUG_LEVEL=5 # Verbose
    -DDEBUG_ESP_CORE
    -DDEBUG_ESP_WIFI
    -O0                  # No optimization
    -g3                  # Full debug info
```

## Environment Variables

You can use environment variables in platformio.ini:

```ini
[env]
upload_port = ${env.UPLOAD_PORT}
upload_speed = ${env.UPLOAD_SPEED}
```

Set in shell:
```bash
export UPLOAD_PORT=COM9
export UPLOAD_SPEED=921600
```

---

*Reference guide for PlatformIO ESP32-S3 projects*

