#include <Arduino.h>
#include <SPI.h>
#include <GxEPD2_BW.h>
#include <epd/GxEPD2_750_T7.h>
#include <Fonts/FreeMonoBold18pt7b.h>
#include <WiFi.h>
#include <time.h>
#include "secrets.h"
#include "util.h"
#include <esp32_cert_bundle.h>
#include "widgets.h"

#include "pins.h"
#include <U8g2_for_Adafruit_GFX.h>

// Pins: SCK=13, MOSI=14, CS=15, RST=12, DC=11, BUSY=10
GxEPD2_BW<GxEPD2_750_T7, GxEPD2_750_T7::HEIGHT> display(
  GxEPD2_750_T7(DISPLAY_CS, DISPLAY_DC, DISPLAY_RST, DISPLAY_BUSY)
);

void setup() {
  Serial.begin(115200);
#if defined(WIFI_SSID) && defined(WIFI_PASS)
  initWIFI();
#endif
  initTime();

#ifdef REDRAW_DASHBOARD_BUTTON
  initRedrawDashboardButton();
#endif
#ifdef BRIGHTNESS_SENSOR
  pinMode(BRIGHTNESS_SENSOR, INPUT);
#endif

#ifdef TEMP_SENSOR_DATA
  dht.begin();
  Serial.println("DHT11 Temperature & Humidity Sensor Started");
#endif

  startWebServer();

  sharedClientSecure.setCACertBundle(x509_crt_bundle, x509_crt_bundle_len);

  JsonDocument config;
  if (!fetchConfig(config)) {
    Serial.println("Failed to fetch config!");
  }
  else {
    buildWidgets(config);
  }

  SPI.begin(DISPLAY_SCK, -1, DISPLAY_MOSI, DISPLAY_CS);
  display.init(115200, true, 20, false);
  display.setRotation(0);

  u8g2Fonts.begin(display);
  u8g2Fonts.setFontMode(1);
  u8g2Fonts.setForegroundColor(GxEPD_BLACK);
  u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
}


bool lastRedrawDasboardButton = LOW;

void loop()
{
  unsigned long now = millis();
  bool anyDirty = false;
  int isDark = digitalRead(BRIGHTNESS_SENSOR);

  bool currentRedrawDasboardButton = digitalRead(REDRAW_DASHBOARD_BUTTON);
  bool buttonPressed = (lastRedrawDasboardButton == LOW && currentRedrawDasboardButton == HIGH);
  lastRedrawDasboardButton = currentRedrawDasboardButton;

  for (size_t i = 0; i < widgets.size(); i++) {
    if (!isDark && widgets[i]->tick(now, buttonPressed)) {
      anyDirty = true;
    }
  }

  // Only refresh the physical screen if at least one widget's data changed
  if ((!isDark && anyDirty) || buttonPressed) {
    redrawDashboard(display);
  }
  lastRedrawDasboardButton = currentRedrawDasboardButton;

  delay(50);
}
