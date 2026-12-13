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
#include "widgets/DateWidget.h"
#include "widgets/NameWidget.h"
#include "widgets/WeatherWidget.h"
#include "widgets/IndoorTempWidget.h"
#include "widgets/MonitoringWidget.h"
#include "widgets/TodoWidget.h"
#include "widgets/CalendarWidget.h"
#include "widgets/WifiWidget.h"
#include "widgets/WidgetGroup.h"
#include "monitor/NbaMonitor.h"
#include "monitor/TradingMonitor.h"
#include "pins.h"
#include <U8g2_for_Adafruit_GFX.h>

// Pins: SCK=13, MOSI=14, CS=15, RST=12, DC=11, BUSY=10
GxEPD2_BW<GxEPD2_750_T7, GxEPD2_750_T7::HEIGHT> display(
  GxEPD2_750_T7(DISPLAY_CS, DISPLAY_DC, DISPLAY_RST, DISPLAY_BUSY)
);

WiFiClientSecure sharedClientSecure;
WiFiClient sharedClient;

int16_t defaultBorderRadius = 5;

// Temp sensor stuff
#ifdef TEMP_SENSOR_DATA
DHT dht(TEMP_SENSOR_DATA, DHTTYPE);
#endif
// Better fonts with Latin-1 support
U8G2_FOR_ADAFRUIT_GFX u8g2Fonts;

std::vector<BaseWidget*> widgets;

void redrawDashboard() {
  display.setFullWindow();
  display.fillScreen(GxEPD_WHITE);

  for (size_t i = 0; i < widgets.size(); i++) {
    widgets[i]->draw(display);
    widgets[i]->clearDirty();
  }

  display.display();
  display.hibernate();
}

BaseWidget* makeWidget(JsonObjectConst w, int16_t borderRadius) {
  const char* type = w["type"] | "";
  int16_t x = w["x"], y = w["y"], ww = w["w"], hh = w["h"];

  if (!strcmp(type, "name"))    return new NameWidget(x, y, ww, hh, borderRadius, u8g2Fonts);
  if (!strcmp(type, "date"))    return new DateWidget(x, y, ww, hh, borderRadius, u8g2Fonts);
  if (!strcmp(type, "weather")) return new WeatherWidget(x, y, ww, hh, borderRadius, u8g2Fonts, sharedClientSecure);
  if (!strcmp(type, "indoorTemp"))    return new IndoorTempWidget(x, y, ww, hh, borderRadius, u8g2Fonts, dht);
  if (!strcmp(type, "wifi"))    return new WifiWidget(x, y, ww, hh, borderRadius, u8g2Fonts);
  if (!strcmp(type, "monitor")) {
    MonitoringWidget* monitor = new MonitoringWidget(x, y, ww, hh, borderRadius, u8g2Fonts);
    for (JsonObjectConst m : w["monitors"].as<JsonArrayConst>()) {
      const char* monType = m["type"] | "";
      if (!strcmp(monType, "nba")) {
        monitor->addMonitor(new NbaMonitor(std::string(m["team"] | "???"), sharedClientSecure));
      }
      else if (!strcmp(monType, "stock")) {
        monitor->addMonitor(new TradingMonitor(std::string(m["ticker"] | "???"), sharedClientSecure));
      } else {
        Serial.printf("Unknown monitor type: %s\n", monType);
      }
    }
    return monitor;
  }
  if (!strcmp(type, "todo"))    return new TodoWidget(x, y, ww, hh, borderRadius, u8g2Fonts, sharedClient);
  if (!strcmp(type, "calendar"))    return new CalendarWidget(x, y, ww, hh, borderRadius, u8g2Fonts, sharedClientSecure);
  
  // TODO
  if (!strcmp(type, "group")) {
    // WidgetGroup group(borderRadius, u8g2Fonts, groupWidgets);
  }

  return nullptr;
}

bool buildWidgets(const JsonDocument& doc) {
  JsonArrayConst arr = doc["widgets"].as<JsonArrayConst>();
  if (arr.isNull()) return false;

  for (JsonObjectConst w : arr) {
    if (BaseWidget* bw = makeWidget(w, doc["borderRadius"] | 0)) widgets.push_back(bw);
    else Serial.printf("Unknown widget type: %s\n", (const char*)(w["type"] | "?"));
  }
  return !widgets.empty();
}

void setup() {
  Serial.begin(115200);
#ifdef WIFI_SSID && WIFI_PASS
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
    if (buttonPressed && false) {
      JsonDocument config;
      if (!fetchConfig(config)) {
        Serial.println("Failed to fetch config!");
      }
      else {
        buildWidgets(config);
      }
    }
    redrawDashboard();
  }
  lastRedrawDasboardButton = currentRedrawDasboardButton;

  delay(50);
}
