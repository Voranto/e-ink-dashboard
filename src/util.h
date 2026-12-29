#pragma once
#include "pins.h"
#include "secrets.h"
#include <ArduinoJson.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ESPAsyncWebServer.h> 
#include "widgets.h"
#include "utils/fontTable.h"

// Pins: SCK=13, MOSI=14, CS=15, RST=12, DC=11, BUSY=10
GxEPD2_BW<GxEPD2_750_T7, GxEPD2_750_T7::HEIGHT> display(
  GxEPD2_750_T7(DISPLAY_CS, DISPLAY_DC, DISPLAY_RST, DISPLAY_BUSY)
);

void initWIFI() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");

  // 5 seconds worth of attempts
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 50) {
    delay(100);
    Serial.print(".");
    attempts += 1;
  }
  if (attempts == 50) {
    Serial.println(" failed!");
  }
  else {
    Serial.println(" connected!");
  }
}

const char* tzInfo    = "CET-1CEST,M3.5.0,M10.5.0/3";
const char* ntpServer = "de.pool.ntp.org";
void initTime() {
  // Sync time and apply timezone rules
  configTzTime(tzInfo, ntpServer);

  // Wait until NTP actually returns valid time before drawing
  struct tm timeinfo;
  Serial.print("Waiting for NTP sync");
  // 5 seconds worth of attempts
  int attempts = 0;
  while (!getLocalTime(&timeinfo) && attempts < 10) {
    // Reduced delay because getLocalTime has itw own delay.
    Serial.print(".");
    attempts += 1;
  }
  if (attempts == 10) {
    Serial.println(" failed!");
  }
  else {
    Serial.println(" synced!");
  }
}


String getCapabilities() {
  JsonDocument doc;

  JsonArray fonts = doc["fonts"].to<JsonArray>();
  for (const FontEntry& f : fontTable) fonts.add(f.name);

  doc["display"]["width"]  = display.width();
  doc["display"]["height"] = display.height();

  String out;
  serializeJson(doc, out);
  return out;
}

AsyncWebServer server(80); 
void startWebServer() {
  server.on("/hello-world", HTTP_GET, [](AsyncWebServerRequest* request) { 
    Serial.println("ESP32 Web Server: New request received:");  
    Serial.println("GET /");
    request->send(200, "text/html", "hello world"); 
  }); 
  server.on("/capabilities", HTTP_GET, [](AsyncWebServerRequest* request) { 
    Serial.println("ESP32 Web Server: New request received:");  
    Serial.println("GET /capabilities");
    request->send(200, "application/json", getCapabilities()); 
  }); 
  server.begin();
}


void initRedrawDashboardButton() {
  pinMode(REDRAW_DASHBOARD_BUTTON, INPUT);
}

bool fetchConfig(JsonDocument& doc) {
  WiFiClient client;
  HTTPClient http;
  http.setReuse(false);
  http.useHTTP10(true);
  http.begin(client, CONF_URL);

  int code = http.GET();
  if (code != HTTP_CODE_OK) {
    Serial.printf("Config HTTP error: %d\n", code);
    http.end();
    return false;
  }

  DeserializationError err = deserializeJson(doc, http.getStream());
  http.end();
  if (err) {
    Serial.printf("Config JSON error: %s\n", err.c_str());
    return false;
  }
  return true;
}


void redrawDashboard(GxEPD2_BW<GxEPD2_750_T7, GxEPD2_750_T7::HEIGHT>& display) {
  display.setFullWindow();
  display.fillScreen(GxEPD_WHITE);

  for (size_t i = 0; i < widgets.size(); i++) {
    widgets[i]->draw(display);
    widgets[i]->clearDirty();
  }

  display.display();
  display.hibernate();
}