#include <Arduino.h>

void setup() {
  // USB CDC Serial initialization
  Serial.begin(115200);
  
  // CRITICAL: Delay for USB CDC enumeration (ESP32-S3 specific)
  delay(2000);  // Production: 1-2 seconds
  // delay(5000);  // Development: 5 seconds to catch serial monitor
  
  // Wait for serial connection (optional, with timeout)
  while (!Serial && millis() < 10000) {
    delay(100);
  }
  
  Serial.println("========================================");
  Serial.println("XIAO ESP32S3 - Minimal Example");
  Serial.println("========================================");
  Serial.printf("CPU Frequency: %d MHz\n", getCpuFrequencyMhz());
  Serial.printf("Free Heap: %d bytes\n", ESP.getFreeHeap());
  Serial.printf("PSRAM: %d bytes\n", ESP.getFreePsram());
  Serial.println("========================================");
  Serial.println("LED will blink every second...");
  Serial.println();
  
  // Configure built-in LED
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  // Blink LED
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.println("LED ON");
  delay(500);
  
  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("LED OFF");
  delay(500);
  
  // Prevent watchdog timeout
  yield();
}

