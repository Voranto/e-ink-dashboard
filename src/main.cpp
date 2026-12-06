#include <Arduino.h>
#include <SPI.h>
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold18pt7b.h>
#include <WiFi.h>
#include <time.h>
#include "secrets.h"

// Verified pins: SCK=13, MOSI=14, CS=15, RST=12, DC=11, BUSY=10
GxEPD2_BW<GxEPD2_750_T7, GxEPD2_750_T7::HEIGHT> display(
  GxEPD2_750_T7(15, 11, 12, 10)
);

const char* tzInfo    = "CET-1CEST,M3.5.0,M10.5.0/3";
const char* ntpServer = "de.pool.ntp.org";


void setup() {
  Serial.begin(115200);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" connected!");

  // Sync time and apply timezone rules
  configTzTime(tzInfo, ntpServer);

    
  SPI.begin(13, -1, 14, 15);
  display.init(115200, true, 20, false);
  display.setRotation(0);

  display.setFullWindow();
  display.firstPage();
  
  display.fillScreen(GxEPD_WHITE);

  // Draw a framed banner and circle badge
  display.drawRoundRect(40, 40, 720, 400, 20, GxEPD_BLACK);
  display.fillCircle(400, 210, 70, GxEPD_BLACK);
  display.fillCircle(400, 210, 45, GxEPD_WHITE);

  // Draw centered-ish label below
  display.setFont(&FreeMonoBold18pt7b);
  display.setTextColor(GxEPD_BLACK);
  display.setCursor(255, 340);
  display.print("HELLO E-INK!");



  display.hibernate();

}

void loop()
{
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) {
        Serial.println("Waiting for NTP time sync...");
    } else {
        // Print formatted date and time (e.g., 2026-12-06 17:45:00)
        Serial.println(&timeinfo, "%Y-%m-%d %H:%M:%S");
        
        // Or access individual integers:
        // timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec
    }
    delay(1000);
}
