#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <ESPAsync_WiFiManager.h>
#include <Preferences.h>
#include "esp_wifi.h"

const char* AP_SSID = "XIAO_ESP32S3_Config";

// CRITICAL: Defer object creation to setup()
AsyncWebServer* server = nullptr;
AsyncDNSServer* dnsServer = nullptr;
ESPAsync_WiFiManager* wifiManager = nullptr;

void setup() {
  // USB CDC Serial initialization
  Serial.begin(115200);
  delay(2000);  // USB CDC delay
  
  Serial.println("========================================");
  Serial.println("XIAO ESP32S3 - WiFi Web Server Example");
  Serial.println("========================================");
  
  // Create network objects in setup() (not globally)
  server = new AsyncWebServer(80);
  dnsServer = new AsyncDNSServer();
  wifiManager = new ESPAsync_WiFiManager(server, dnsServer);
  
  // Check for stored WiFi credentials
  wifi_config_t wifi_config;
  String storedSSID = "";
  bool hasCredentials = false;
  
  if (esp_wifi_get_config(WIFI_IF_STA, &wifi_config) == ESP_OK) {
    storedSSID = String((char*)wifi_config.sta.ssid);
    hasCredentials = (storedSSID.length() > 0);
  }
  
  if (hasCredentials) {
    Serial.print("Found stored WiFi: ");
    Serial.println(storedSSID);
    Serial.println("Attempting connection...");
    
    wifiManager->setConnectTimeout(10);
    if (wifiManager->autoConnect(AP_SSID)) {
      Serial.println("WiFi connected!");
      Serial.print("IP Address: ");
      Serial.println(WiFi.localIP());
    } else {
      Serial.println("Failed to connect, starting config portal");
      wifiManager->startConfigPortal(AP_SSID);
    }
  } else {
    Serial.println("No WiFi credentials found");
    Serial.println("Starting configuration portal...");
    Serial.print("Connect to: ");
    Serial.println(AP_SSID);
    wifiManager->startConfigPortal(AP_SSID);
  }
  
  // Setup web server routes
  server->on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    String html = "<!DOCTYPE html><html><head><title>XIAO ESP32S3</title></head><body>";
    html += "<h1>XIAO ESP32S3 Web Server</h1>";
    html += "<p>WiFi Connected!</p>";
    html += "<p>IP Address: " + WiFi.localIP().toString() + "</p>";
    html += "<p>Free Heap: " + String(ESP.getFreeHeap()) + " bytes</p>";
    html += "<p>Uptime: " + String(millis() / 1000) + " seconds</p>";
    html += "</body></html>";
    request->send(200, "text/html", html);
  });
  
  server->on("/api/status", HTTP_GET, [](AsyncWebServerRequest *request){
    String json = "{";
    json += "\"heap\":" + String(ESP.getFreeHeap()) + ",";
    json += "\"uptime\":" + String(millis() / 1000) + ",";
    json += "\"ip\":\"" + WiFi.localIP().toString() + "\"";
    json += "}";
    request->send(200, "application/json", json);
  });
  
  server->begin();
  Serial.println("HTTP server started");
  Serial.println("========================================");
}

void loop() {
  // Handle WiFi manager
  if (wifiManager) {
    wifiManager->process();
  }
  
  // Prevent watchdog timeout
  yield();
}

