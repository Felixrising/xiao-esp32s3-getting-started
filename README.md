# Seeed XIAO ESP32S3 - Getting Started Guide

> A comprehensive resource for getting started with the Seeed Studio XIAO ESP32S3 board using PlatformIO in VSCode or Cursor.

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![PlatformIO](https://img.shields.io/badge/Platform-PlatformIO-blue.svg)](https://platformio.org/)

## 🚀 Quick Start

This repository provides everything you need to get up and running with the Seeed XIAO ESP32S3 board:

- **Complete setup guides** for PlatformIO
- **Working code examples** and templates
- **Configuration references** for different use cases
- **Troubleshooting tips** and best practices

## 📚 Documentation

### [Quick Start Guide](docs/XIAO_ESP32S3_QUICK_START.md)
Complete setup guide for new projects, including:
- PlatformIO configuration templates
- Minimal working sketches
- GPIO pin reference
- Upload procedures
- Troubleshooting guide

### [PlatformIO Configuration Reference](docs/PLATFORMIO_CONFIGURATION_REFERENCE.md)
Comprehensive PlatformIO configuration guide:
- Complete environment templates (minimal, development, production, OTA)
- Build flags explained
- Partition table templates
- Library dependency patterns
- Build commands reference

### [Code Initialization Guide](docs/CODE_INITIALIZATION_GUIDE.md)
Deep dive into ESP32-S3 initialization:
- Detailed initialization phases
- Critical design patterns
- Memory management strategies
- Error handling approaches
- Common issues and solutions

## 🎯 Why XIAO ESP32S3?

### Key Advantages
- ✅ **External Antenna Support** - U.FL connector for extended WiFi range
- ✅ **Compact Size** - 21mm x 17.5mm footprint
- ✅ **8MB Flash** - Ample space for OTA, filesystem, dual app partitions
- ✅ **2MB PSRAM** - Additional memory for complex applications
- ✅ **USB-C Native** - Built-in USB CDC for debugging
- ✅ **ESP32-S3 Core** - Dual-core 240MHz with WiFi and BLE

## ⚡ Quick Example

### Minimal Working Configuration

**platformio.ini:**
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

build_flags = 
    -DESP32_S3
    -DARDUINO_USB_CDC_ON_BOOT=1
    -DARDUINO_USB_MODE=1
    -DBOARD_HAS_PSRAM
```

**src/main.cpp:**
```cpp
#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(2000);  // USB CDC initialization delay
  
  Serial.println("XIAO ESP32S3 Starting...");
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(500);
  digitalWrite(LED_BUILTIN, LOW);
  delay(500);
}
```

## ⚠️ Critical Requirements

### 1. USB CDC Serial Delay
**MANDATORY:** Always include a delay after `Serial.begin()`:
```cpp
Serial.begin(115200);
delay(1000);  // Production: 1-2 seconds
// or delay(5000);  // Development: 5 seconds
```

### 2. Manual Boot Mode for Uploads
The XIAO ESP32S3 **ALWAYS** requires manual boot mode entry:
1. Disconnect USB-C cable
2. Hold down BOOT button
3. Connect USB-C while holding BOOT
4. Press and release RESET while holding BOOT
5. Release BOOT button
6. Immediately run: `pio run -e xiao_esp32s3 -t upload`

### 3. Deferred Global Object Construction
Don't create complex objects globally - create them in `setup()`:
```cpp
// ❌ BAD - Will crash
AsyncWebServer server(80);

// ✅ GOOD - Create in setup()
AsyncWebServer* server = nullptr;
// In setup():
server = new AsyncWebServer(80);
```

## 📁 Repository Structure

```
.
├── README.md                          # This file
├── docs/                              # Documentation
│   ├── XIAO_ESP32S3_QUICK_START.md
│   ├── PLATFORMIO_CONFIGURATION_REFERENCE.md
│   ├── CODE_INITIALIZATION_GUIDE.md
│   └── README.md                      # Documentation index
├── examples/                          # Code examples
│   ├── minimal/                       # Minimal blink example
│   ├── wifi-webserver/                # WiFi + Web server
│   └── ota/                           # OTA update example
└── LICENSE                            # MIT License
```

## 🛠️ Examples

Check out the [examples](examples/) directory for complete working projects:
- **Minimal** - Basic blink test
- **WiFi Web Server** - Full web server with WiFi manager
- **OTA** - Over-the-air update setup

## 📖 Getting Started

1. **Install PlatformIO** in VSCode or Cursor
2. **Clone this repository** or copy the configuration templates
3. **Follow the [Quick Start Guide](docs/XIAO_ESP32S3_QUICK_START.md)**
4. **Start with the minimal example** to verify your setup
5. **Explore the examples** for more advanced use cases

## 🔧 Common Commands

```bash
# Build
pio run -e xiao_esp32s3

# Upload (after entering boot mode)
pio run -e xiao_esp32s3 -t upload

# Upload filesystem
pio run -e xiao_esp32s3 -t uploadfs

# Monitor serial
pio device monitor -e xiao_esp32s3

# List devices
pio device list
```

## 🐛 Troubleshooting

### No Serial Output
- Press RESET button after upload
- Increase USB CDC delay to 5-10 seconds
- Try different USB cable (data-capable)
- Use USB 2.0 port instead of 3.0

### Upload Fails
- Verify boot mode sequence completed
- Try slower upload speed: `upload_speed = 460800`
- Check Windows Device Manager for COM port

### Boot Loop
- Check for global object constructors (defer to setup())
- Verify USB CDC delay is present
- Add `yield()` in loop()

See the [Quick Start Guide](docs/XIAO_ESP32S3_QUICK_START.md#troubleshooting) for more troubleshooting tips.

## 📝 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🤝 Contributing

Contributions, issues, and feature requests are welcome! Feel free to check the [issues page](../../issues).

## 🔗 Resources

- [Seeed XIAO ESP32S3 Wiki](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/)
- [ESP32-S3 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf)
- [PlatformIO ESP32 Platform](https://docs.platformio.org/en/latest/platforms/espressif32.html)
- [PlatformIO Documentation](https://docs.platformio.org/)

## ⭐ Show Your Support

If this resource helped you, please consider giving it a star! ⭐

---

**Made with ❤️ for the ESP32-S3 community**

