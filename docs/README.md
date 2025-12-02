# Documentation Index

Welcome to the Seeed XIAO ESP32S3 Getting Started documentation!

## 📚 Available Guides

### [Quick Start Guide](XIAO_ESP32S3_QUICK_START.md)
**Start here!** Complete setup guide for new projects using Seeed XIAO ESP32S3. Includes:
- PlatformIO configuration templates
- Minimal working sketches
- GPIO pin reference
- Upload procedures
- Troubleshooting guide
- Best practices

**Use When:**
- Starting a new XIAO ESP32S3 project
- Setting up development environment
- Need quick reference for configuration
- Troubleshooting hardware issues

### [PlatformIO Configuration Reference](PLATFORMIO_CONFIGURATION_REFERENCE.md)
Comprehensive PlatformIO configuration guide. Includes:
- Complete environment templates (minimal, development, production, OTA)
- Build flags explained
- Partition table templates
- Library dependency patterns
- Build commands reference
- Performance tuning guides

**Use When:**
- Configuring PlatformIO for ESP32-S3
- Setting up build environments
- Optimizing boot time or code size
- Understanding build flags

### [Code Initialization Guide](CODE_INITIALIZATION_GUIDE.md)
Deep dive into ESP32-S3 initialization sequence and architecture. Includes:
- Detailed initialization phases
- Critical design patterns (deferred construction, USB CDC timing, etc.)
- Memory management strategies
- Error handling approaches
- Common issues and solutions
- Extension points for new features

**Use When:**
- Understanding the codebase architecture
- Debugging initialization issues
- Adapting code for new projects
- Learning ESP32-S3 patterns

## 🚀 Quick Navigation

### For New Projects
1. Start with **[Quick Start Guide](XIAO_ESP32S3_QUICK_START.md)** - Copy the minimal template
2. Reference **[PlatformIO Configuration Reference](PLATFORMIO_CONFIGURATION_REFERENCE.md)** - Configure build
3. Follow **[Code Initialization Guide](CODE_INITIALIZATION_GUIDE.md)** - Understand initialization

### For Debugging
1. Check **[Code Initialization Guide](CODE_INITIALIZATION_GUIDE.md)** - Common issues section
2. Review **[Quick Start Guide](XIAO_ESP32S3_QUICK_START.md)** - Troubleshooting guide
3. Verify **[PlatformIO Configuration Reference](PLATFORMIO_CONFIGURATION_REFERENCE.md)** - Configuration issues

### For Optimization
1. See **[Code Initialization Guide](CODE_INITIALIZATION_GUIDE.md)** - Performance considerations
2. Check **[PlatformIO Configuration Reference](PLATFORMIO_CONFIGURATION_REFERENCE.md)** - Build flags
3. Review boot time optimization strategies

## ⚠️ Critical Requirements

### Essential Build Flags
```ini
-DARDUINO_USB_CDC_ON_BOOT=1  # CRITICAL for ESP32-S3
-DARDUINO_USB_MODE=1
-DBOARD_HAS_PSRAM
```

### Critical Setup Requirements
1. **USB CDC Delay** - Always include 1-5 second delay after `Serial.begin()`
2. **Deferred Construction** - Don't create complex objects globally
3. **Boot Mode** - Manual boot mode required for every serial upload
4. **Partition Label** - Use "spiffs" label for LittleFS compatibility
5. **NVS for Small Data** - Use Preferences instead of LittleFS for config

### Common Patterns
- **Deferred Global Objects:** Use pointers, create in setup()
- **Graceful Degradation:** Continue on non-critical failures
- **Non-Blocking Operations:** Use async libraries, yield() in loops
- **Error Handling:** Log errors, don't crash

## 📋 Project Templates

### Minimal Template
Copy from [Quick Start Guide](XIAO_ESP32S3_QUICK_START.md) - Basic blink test

### WiFi + Web Server Template
Copy from [Quick Start Guide](XIAO_ESP32S3_QUICK_START.md) - Full web server setup

### Production Template
Copy from [PlatformIO Configuration Reference](PLATFORMIO_CONFIGURATION_REFERENCE.md) - Optimized build

---

*Documentation based on PowerLinkESP v2.0-RC1 - Updated for public use*
