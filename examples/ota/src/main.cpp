#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <ESPAsync_WiFiManager.h>
#include <ArduinoOTA.h>
#include "esp_wifi.h"

const char* AP_SSID = "XIAO_ESP32S3_OTA";
const char* HOSTNAME = "xiao-esp32s3";

// Defer object creation
AsyncWebServer* server = nullptr;
AsyncDNSServer* dnsServer = nullptr;
ESPAsync_WiFiManager* wifiManager = nullptr;

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println("========================================");
  Serial.println("XIAO ESP32S3 - OTA Update Example");
  Serial.println("========================================");
  
  // Create network objects
  server = new AsyncWebServer(80);
  dnsServer = new AsyncDNSServer();
  wifiManager = new ESPAsync_WiFiManager(server, dnsServer);
  
  // Check for WiFi credentials
  wifi_config_t wifi_config;
  String storedSSID = "";
  bool hasCredentials = false;
  
  if (esp_wifi_get_config(WIFI_IF_STA, &wifi_config) == ESP_OK) {
    storedSSID = String((char*)wifi_config.sta.ssid);
    hasCredentials = (storedSSID.length() > 0);
  }
  
  if (hasCredentials) {
    Serial.print("Connecting to: ");
    Serial.println(storedSSID);
    wifiManager->setConnectTimeout(10);
    if (wifiManager->autoConnect(AP_SSID)) {
      Serial.println("WiFi connected!");
      Serial.print("IP: ");
      Serial.println(WiFi.localIP());
    } else {
      wifiManager->startConfigPortal(AP_SSID);
    }
  } else {
    Serial.println("Starting config portal...");
    wifiManager->startConfigPortal(AP_SSID);
  }
  
  // Setup OTA
  ArduinoOTA.setHostname(HOSTNAME);
  ArduinoOTA.setPassword("ota_password");  // Change this!
  
  ArduinoOTA.onStart([]() {
    Serial.println("OTA Update Started");
  });
  
  ArduinoOTA.onEnd([]() {
    Serial.println("\nOTA Update Finished");
  });
  
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
  });
  
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("Error[%u]: ", error);
    if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
    else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
    else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
    else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
    else if (error == OTA_END_ERROR) Serial.println("End Failed");
  });
  
  ArduinoOTA.begin();
  Serial.println("OTA Ready");
  Serial.print("Hostname: ");
  Serial.println(HOSTNAME);
  Serial.println("========================================");
}

void loop() {
  // Handle OTA
  ArduinoOTA.handle();
  
  // Handle WiFi manager
  if (wifiManager) {
    wifiManager->process();
  }
  
  yield();
}

