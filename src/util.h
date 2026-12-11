#pragma once
#include "pins.h"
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