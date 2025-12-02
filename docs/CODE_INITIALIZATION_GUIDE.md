# PowerLinkESP Code Initialization Guide

## Overview

This document explains the initialization sequence and architecture of the PowerLinkESP firmware, focusing on the ESP32-S3 implementation. Understanding this flow is essential for debugging, extending, or adapting the code for other projects.

## Initialization Sequence

### Phase 1: Hardware & Serial Initialization

```cpp
void setup() {
  // 1. USB CDC Serial (ESP32-S3 specific)
  Serial.begin(115200);
  
  #if defined(DEBUG)
    delay(5000);  // Development: wait for serial monitor
  #else
    delay(1000);  // Production: fast boot
  #endif
  
  while (!Serial && millis() < 10000) {
    delay(100);
  }
}
```

**Key Points:**
- ESP32-S3 uses USB CDC for serial communication
- Requires 1-5 second delay for USB enumeration
- Debug vs Production modes have different delays

### Phase 2: Filesystem Mount

```cpp
// Initialize LittleFS with auto-format on first boot
if (!LittleFS.begin(true)) {  // true = format on fail
  // Continue without filesystem for debugging
}
```

**Key Points:**
- Auto-formats on first boot if partition exists
- Graceful failure - continues without filesystem
- Used for web files (HTML, JS, CSS)

### Phase 3: SoftwareSerial Initialization

```cpp
// Initialize SoftwareSerial for PSU communication
virtualSerial.begin(9600, SWSERIAL_8N1, RXPin, TXPin, false);
```

**Key Points:**
- GPIO 6 (TX) and GPIO 7 (RX) for XIAO ESP32S3
- 9600 baud for PSU communication
- Initialized early to be ready for use

### Phase 4: Triple Reset Detector

```cpp
// Custom triple reset detector using NVS
Preferences trdPrefs;
if (trdPrefs.begin("trd", false)) {
  lastResetTime = trdPrefs.getULong64("lastReset", 0);
  resetCount = trdPrefs.getInt("count", 0);
  // ... reset detection logic
}
```

**Key Points:**
- Uses NVS (Preferences) for persistence
- Tracks resets within 15-second window
- 3 resets = factory reset (clears WiFi credentials)

### Phase 5: Network Objects Creation (Deferred)

```cpp
// CRITICAL: Objects created in setup(), not globally
// This prevents crashes during global initialization
server = new AsyncWebServer(80);
dnsServer = new AsyncDNSServer();
wifiManager = new ESPAsync_WiFiManager(server, dnsServer);
```

**Why Deferred?**
- Global object constructors can crash on ESP32-S3
- Deferring to `setup()` ensures proper initialization order
- Allows error handling and logging

### Phase 6: WiFi Credentials Check

```cpp
// Check for stored WiFi credentials
wifi_config_t wifi_config;
esp_err_t err = esp_wifi_get_config(WIFI_IF_STA, &wifi_config);
if (err == ESP_OK) {
  storedSSID = String((char*)wifi_config.sta.ssid);
  hasCredentials = (storedSSID.length() > 0);
}

// Scan for network and report RSSI
int n = WiFi.scanNetworks();
// ... find configured network and report signal strength
```

**Key Points:**
- Uses ESP32 WiFi API for reliable credential detection
- Scans networks to report RSSI before connection
- Provides detailed connection diagnostics

### Phase 7: WiFi Connection

```cpp
if (tripleResetDetected) {
  // Factory reset - start config portal
  wifiManager->startConfigPortal(AP_SSID);
} else if (hasCredentials) {
  // Auto-connect with 10s timeout
  wifiManager->setConnectTimeout(10);
  wifiManager->autoConnect(AP_SSID);
} else {
  // No credentials - start config portal
  wifiManager->startConfigPortal(AP_SSID);
}
```

**Key Points:**
- Different timeouts for known vs unknown networks
- Automatic fallback to config portal
- Config portal stays open until configured

### Phase 8: Time & NTP Configuration

```cpp
configTime();  // Configure timezone and NTP servers
```

**Key Points:**
- Non-blocking (happens in background)
- Uses configured timezone and NTP servers
- Required for timestamped logging

### Phase 9: HTTP Server Setup

```cpp
// Register all routes
server->on("/", HTTP_GET, handleIndex);
server->on("/data", HTTP_GET, handleData);
// ... more routes

// Serve static files from LittleFS
server->serveStatic("/index.html", LittleFS, "/index.html");
server->serveStatic("/chart.js", LittleFS, "/chart.js");

server->begin();
```

**Key Points:**
- AsyncWebServer handles multiple connections
- Static files served from LittleFS
- Routes registered before server starts

### Phase 10: OTA Service

```cpp
ArduinoOTA.begin();
```

**Key Points:**
- Enables over-the-air updates
- Uses mDNS for discovery (esp32-xxxxx.local)
- Handled in main loop

### Phase 11: Task Scheduler

```cpp
runner.init();
static Task task1(5000, TASK_FOREVER, &taskPSU1_V);
task1.enable();
runner.addTask(task1);
// ... more tasks
```

**Key Points:**
- Staggered intervals to avoid PSU overload
- Non-blocking task execution
- Tasks run in main loop via `runner.execute()`

## Main Loop Architecture

```cpp
void loop() {
  // Heartbeat indicator
  static unsigned long lastHeartbeat = 0;
  if (millis() - lastHeartbeat > 10000) {
    Serial.print(".");
    lastHeartbeat = millis();
  }
  
  // Triple reset cleanup (every 30 seconds)
  // ... timeout cleanup logic
  
  // Core loop functions
  runner.execute();        // Task scheduler
  readSerial();            // PSU serial communication
  processQueue();          // Command queue processing
  adjustTaskIntervals();   // Dynamic task rate adjustment
  ArduinoOTA.handle();     // OTA update handling
  
  yield();  // Prevent watchdog triggers
}
```

**Key Points:**
- Non-blocking design throughout
- Tasks execute cooperatively
- `yield()` prevents watchdog timeouts

## Critical Design Patterns

### 1. Deferred Global Object Construction

**Problem:** Global constructors crash on ESP32-S3  
**Solution:** Use pointers, create in `setup()`

```cpp
// ❌ BAD - Crashes during global init
AsyncWebServer server(80);

// ✅ GOOD - Created in setup()
AsyncWebServer* server = nullptr;
// In setup():
server = new AsyncWebServer(80);
```

### 2. USB CDC Serial Timing

**Problem:** Serial not ready immediately on ESP32-S3  
**Solution:** Delay and wait loop

```cpp
Serial.begin(115200);
delay(1000);  // Production
// or delay(5000);  // Development
while (!Serial && millis() < 10000) {
  delay(100);
}
```

### 3. LittleFS Mount Failure Handling

**Problem:** Early return leaves device in bad state  
**Solution:** Continue without filesystem

```cpp
if (!LittleFS.begin(true)) {
  DEBUG_LOG("LittleFS mount failed!");
  // Don't return - continue anyway
  // Web interface won't work, but device functions
}
```

### 4. WiFi Credential Detection

**Problem:** Hard to detect stored credentials reliably  
**Solution:** Use ESP32 WiFi API directly

```cpp
wifi_config_t wifi_config;
esp_wifi_get_config(WIFI_IF_STA, &wifi_config);
String ssid = String((char*)wifi_config.sta.ssid);
```

### 5. Non-Blocking Operations

**Problem:** Blocking operations cause watchdog timeouts  
**Solution:** Use async libraries and yield()

```cpp
// ❌ BAD - Blocks
WiFi.begin(ssid, password);
while (WiFi.status() != WL_CONNECTED) {
  delay(1000);
}

// ✅ GOOD - Non-blocking
wifiManager->autoConnect(AP_SSID);
// Connection happens in background
```

## Memory Management

### Heap Usage
- **Free Heap:** ~250KB typical
- **PSRAM:** 8MB available (ESP32-S3)
- **Stack:** Watch for stack overflow in recursive functions

### PSRAM Usage
```cpp
// PSRAM is automatically used for:
// - Large String operations
// - JSON buffers
// - AsyncWebServer request handling
// - Ring buffer logging
```

### Memory Monitoring
```cpp
Serial.printf("Free Heap: %d\n", ESP.getFreeHeap());
Serial.printf("PSRAM Free: %d\n", ESP.getFreePsram());
```

## Error Handling Strategy

### 1. Graceful Degradation
- Continue operation even if non-critical components fail
- Log errors but don't crash
- Provide fallback modes

### 2. Logging Levels
```cpp
#define DEBUG  // Enable verbose logging
DEBUG_LOG("Detailed information");
Serial.println("User-visible messages");
```

### 3. Watchdog Prevention
- Use `yield()` in long loops
- Avoid blocking operations
- Break up long tasks

## Common Initialization Issues

### Issue: Boot Loop
**Cause:** Global object constructor crash  
**Fix:** Defer object creation to `setup()`

### Issue: No Serial Output
**Cause:** USB CDC not ready  
**Fix:** Increase delay, check USB cable

### Issue: LittleFS Mount Fails
**Cause:** Partition not formatted or wrong label  
**Fix:** Use `LittleFS.begin(true)` for auto-format

### Issue: WiFi Credentials Not Detected
**Cause:** Wrong NVS namespace or API  
**Fix:** Use `esp_wifi_get_config()` directly

### Issue: Watchdog Timeout
**Cause:** Blocking operations in loop  
**Fix:** Add `yield()`, use async operations

## Initialization Checklist

For new projects based on this code:

- [ ] USB CDC serial delay configured
- [ ] LittleFS mount with error handling
- [ ] Global objects deferred to setup()
- [ ] WiFi credentials detection working
- [ ] Non-blocking operations throughout
- [ ] Watchdog prevention (yield() in loop)
- [ ] Error logging configured
- [ ] Memory monitoring in place
- [ ] OTA service initialized
- [ ] Task scheduler configured

## Performance Considerations

### Boot Time Optimization
- **Development:** 8-10 seconds (full diagnostics)
- **Production:** 3-4 seconds (minimal logging)
- **USB CDC delay:** Biggest factor (1s vs 5s)

### Runtime Performance
- **Task intervals:** Staggered to avoid overload
- **Queue processing:** Non-blocking with timeouts
- **Serial communication:** Frame-based with timeout

## Extension Points

### Adding New Features
1. **New HTTP Route:**
   ```cpp
   server->on("/newroute", HTTP_GET, handleNewRoute);
   ```

2. **New Scheduled Task:**
   ```cpp
   static Task newTask(10000, TASK_FOREVER, &taskFunction);
   newTask.enable();
   runner.addTask(newTask);
   ```

3. **New Serial Command:**
   ```cpp
   // Add to PSUQueue in readSerial()
   psuQueue.enqueueCommand(command, id, handler);
   ```

## Debugging Tips

### Enable Maximum Verbosity
```cpp
#define DEBUG
#define CORE_DEBUG_LEVEL=5
```

### Monitor Memory
```cpp
Serial.printf("Heap: %d | PSRAM: %d\n", 
              ESP.getFreeHeap(), ESP.getFreePsram());
```

### Check Initialization Order
- Add `Serial.println()` at each phase
- Verify order matches expected sequence
- Check for early returns or crashes

### Test Individual Components
- Comment out sections to isolate issues
- Test with minimal code first
- Gradually add complexity

---

*This guide documents the PowerLinkESP v2.0-RC1 initialization architecture*

