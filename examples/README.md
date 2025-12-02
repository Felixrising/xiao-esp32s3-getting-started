# Code Examples

Complete working examples for the Seeed XIAO ESP32S3 board.

## Available Examples

### [Minimal](minimal/)
The simplest working example - blinks the LED and prints system information.

**Perfect for:**
- First-time setup verification
- Learning the basics
- Hardware validation

### [WiFi Web Server](wifi-webserver/)
Complete WiFi connection and web server setup with configuration portal.

**Features:**
- WiFi Manager with configuration portal
- HTTP web server
- JSON API endpoint
- Deferred object construction pattern

**Perfect for:**
- IoT projects
- Web interfaces
- Remote monitoring

### [OTA Updates](ota/)
Over-the-air firmware update setup with dual partition support.

**Features:**
- OTA update service
- Dual partition support
- WiFi-based updates
- mDNS hostname

**Perfect for:**
- Remote deployments
- Production devices
- Field updates

## Using Examples

1. **Copy the example** to your project directory
2. **Install dependencies** (PlatformIO handles this automatically)
3. **Configure** any settings (WiFi credentials, IP addresses, etc.)
4. **Upload** to your board (remember boot mode!)
5. **Monitor** serial output

## Example Structure

Each example includes:
- `platformio.ini` - PlatformIO configuration
- `src/main.cpp` - Source code
- `README.md` - Example-specific documentation

Some examples may also include:
- `partitions.csv` - Partition table (for OTA)
- Additional configuration files

## Quick Start

```bash
# Copy an example
cp -r examples/minimal my-project
cd my-project

# Build and upload
pio run -e xiao_esp32s3 -t upload
pio device monitor -e xiao_esp32s3
```

## Need Help?

- Check the [main README](../README.md) for setup instructions
- See the [Quick Start Guide](../docs/XIAO_ESP32S3_QUICK_START.md) for detailed information
- Review the [PlatformIO Configuration Reference](../docs/PLATFORMIO_CONFIGURATION_REFERENCE.md) for build options

