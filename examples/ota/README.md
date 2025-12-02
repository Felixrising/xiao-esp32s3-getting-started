# OTA (Over-The-Air) Update Example

Example showing how to set up OTA updates for the Seeed XIAO ESP32S3.

## What This Does

- Connects to WiFi
- Sets up OTA update service
- Allows wireless firmware updates via PlatformIO or Arduino IDE

## Requirements

- **Dual OTA Partitions**: Requires `partitions.csv` with `app0` and `app1` partitions
- **WiFi Connection**: Device must be connected to WiFi
- **OTA Password**: Change the password in `main.cpp`!

## Setup

### First Upload (Serial)

1. Copy this entire folder to your PlatformIO project
2. **First upload must be via serial** (boot mode required)
3. Upload: `pio run -e xiao_esp32s3_ota -t upload`
4. Monitor serial to get device IP address

### Subsequent Uploads (OTA)

1. Update `upload_port` in `platformio.ini` with your device IP
2. Upload: `pio run -e xiao_esp32s3_ota -t upload`
3. No boot mode needed!

## Configuration

### Update Device IP

In `platformio.ini`:
```ini
upload_port = 192.168.1.100  # Your device IP
```

### Change OTA Password

In `src/main.cpp`:
```cpp
ArduinoOTA.setPassword("your_secure_password");
```

### Change Hostname

In `src/main.cpp`:
```cpp
const char* HOSTNAME = "my-device";
```

## OTA via PlatformIO

```bash
# Update IP in platformio.ini first!
pio run -e xiao_esp32s3_ota -t upload
```

## OTA via Arduino IDE

1. Tools → Port → Network Ports → `xiao-esp32s3.local` (or IP)
2. Sketch → Upload

## Partition Table

This example uses a dual OTA partition table:
- `app0`: Active application (0x10000 - 0x170000)
- `app1`: OTA update target (0x170000 - 0x2D0000)
- `spiffs`: Filesystem (0x2D0000 - 0x3E0000)

## Security Note

⚠️ **Change the OTA password!** The default password is for demonstration only.

## Troubleshooting

### OTA Upload Fails
- Verify device IP is correct
- Check device is connected to WiFi
- Ensure device is reachable: `ping <device-ip>`
- Check serial monitor for OTA errors

### Device Not Found
- Use IP address instead of hostname
- Check mDNS is working: `ping xiao-esp32s3.local`

### Partition Error
- Verify `partitions.csv` is in project root
- Check partition sizes match your flash size (8MB for XIAO ESP32S3)

