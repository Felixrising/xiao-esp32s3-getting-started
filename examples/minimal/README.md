# Minimal Example

The simplest working example for the Seeed XIAO ESP32S3 board.

## What This Does

- Initializes USB CDC serial communication
- Blinks the built-in LED
- Prints system information (CPU frequency, heap, PSRAM)

## Setup

1. Copy this entire folder to your PlatformIO project
2. Connect your XIAO ESP32S3 board
3. Enter boot mode (see main README)
4. Upload: `pio run -e xiao_esp32s3 -t upload`
5. Monitor: `pio device monitor -e xiao_esp32s3`

## Key Points

- **USB CDC Delay**: The `delay(2000)` after `Serial.begin()` is CRITICAL for ESP32-S3
- **LED Pin**: Uses `LED_BUILTIN` which is automatically defined
- **Yield**: `yield()` in loop prevents watchdog timeouts

## Expected Output

```
========================================
XIAO ESP32S3 - Minimal Example
========================================
CPU Frequency: 240 MHz
Free Heap: 250000 bytes
PSRAM: 2097152 bytes
========================================
LED will blink every second...

LED ON
LED OFF
LED ON
LED OFF
...
```

