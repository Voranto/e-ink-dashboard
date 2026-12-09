#pragma once
#include "pins.h"
void initWIFI() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" connected!");
}

const char* tzInfo    = "CET-1CEST,M3.5.0,M10.5.0/3";
const char* ntpServer = "de.pool.ntp.org";
void initTime() {
  // Sync time and apply timezone rules
  configTzTime(tzInfo, ntpServer);

  // Wait until NTP actually returns valid time before drawing
  struct tm timeinfo;
  Serial.print("Waiting for NTP sync");
  while (!getLocalTime(&timeinfo)) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" synced!");
}

void initRedrawDashboardButton() {
  pinMode(REDRAW_DASHBOARD_BUTTON, INPUT);
}