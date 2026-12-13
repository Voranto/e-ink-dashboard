#pragma once
#include "pins.h"
#include "secrets.h"
#include <ArduinoJson.h>
#include <WiFi.h>
#include <HTTPClient.h>

void initWIFI() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");

  // 5 seconds worth of attempts
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 10) {
    delay(500);
    Serial.print(".");
    attempts += 1;
  }
  if (attempts == 10) {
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
    delay(50);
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