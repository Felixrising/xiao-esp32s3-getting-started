# WiFi Web Server Example

A complete example showing WiFi connection and web server setup for the Seeed XIAO ESP32S3.

## What This Does

- Connects to WiFi (or starts configuration portal if no credentials)
- Creates a web server with basic routes
- Demonstrates deferred object construction pattern
- Shows WiFi credential detection

## Features

- **WiFi Manager**: Automatic connection or configuration portal
- **Web Server**: HTTP server with JSON API
- **Deferred Construction**: Objects created in setup() to avoid crashes
- **WiFi Credential Detection**: Uses ESP32 WiFi API

## Setup

1. Copy this entire folder to your PlatformIO project
2. Install dependencies (PlatformIO will do this automatically)
3. Connect your XIAO ESP32S3 board
4. Enter boot mode and upload: `pio run -e xiao_esp32s3 -t upload`
5. Monitor serial output: `pio device monitor -e xiao_esp32s3`

## First Run

On first run, the device will:
1. Check for stored WiFi credentials
2. If none found, start a WiFi access point: `XIAO_ESP32S3_Config`
3. Connect to the AP and configure WiFi
4. Once configured, it will auto-connect on subsequent boots

## Web Interface

Once connected:
- **Home**: `http://<device-ip>/` - Basic status page
- **API**: `http://<device-ip>/api/status` - JSON status endpoint

## Key Patterns Demonstrated

### Deferred Object Construction
```cpp
// Objects created in setup(), not globally
AsyncWebServer* server = nullptr;
// In setup():
server = new AsyncWebServer(80);
```

### WiFi Credential Detection
```cpp
wifi_config_t wifi_config;
esp_wifi_get_config(WIFI_IF_STA, &wifi_config);
String ssid = String((char*)wifi_config.sta.ssid);
```

## Expected Serial Output

```
========================================
XIAO ESP32S3 - WiFi Web Server Example
========================================
Found stored WiFi: YourNetwork
Attempting connection...
WiFi connected!
IP Address: 192.168.1.100
HTTP server started
========================================
```

