#pragma once
#include "widgets/DateWidget.h"
#include "widgets/NameWidget.h"
#include "widgets/WeatherWidget.h"
#include "widgets/IndoorTempWidget.h"
#include "widgets/MonitoringWidget.h"
#include "widgets/TodoWidget.h"
#include "widgets/CalendarWidget.h"
#include "widgets/WifiWidget.h"
#include "widgets/WidgetGroup.h"
#include "widgets/IpWidget.h"
#include "widgets/NewsWidget.h"
#include "widgets/WeatherForecastWidget.h"
#include "monitor/NbaMonitor.h"
#include "monitor/TradingMonitor.h"

#include <vector>
#include "utils/fontTable.h"

std::vector<BaseWidget*> widgets;

WiFiClientSecure sharedClientSecure;
WiFiClient sharedClient;

// Better fonts with Latin-1 support
U8G2_FOR_ADAFRUIT_GFX u8g2Fonts;

// Temp sensor stuff
#ifdef TEMP_SENSOR_DATA
DHT dht(TEMP_SENSOR_DATA, DHTTYPE);
#endif

BaseWidget* makeWidget(JsonObjectConst w, int16_t borderRadius) {
  const char* type = w["type"] | "";
  int16_t x = w["x"], y = w["y"], ww = w["w"], hh = w["h"];
  const char* titleFont = w["title-font"] | "";
  const char* contentFont = w["content-font"] | "";

  if (!strcmp(type, "name"))    return new NameWidget(x, y, ww, hh, borderRadius, u8g2Fonts, w["text"], titleFont, contentFont);
  if (!strcmp(type, "date"))    return new DateWidget(x, y, ww, hh, borderRadius, u8g2Fonts, titleFont, contentFont);
  if (!strcmp(type, "weather")) return new WeatherWidget(x, y, ww, hh, borderRadius, u8g2Fonts, sharedClientSecure, titleFont, contentFont);
  if (!strcmp(type, "indoorTemp"))    return new IndoorTempWidget(x, y, ww, hh, borderRadius, u8g2Fonts, dht, titleFont, contentFont);
  if (!strcmp(type, "wifi"))    return new WifiWidget(x, y, ww, hh, borderRadius, u8g2Fonts, titleFont, contentFont);
  if (!strcmp(type, "monitor")) {
    MonitoringWidget* monitor = new MonitoringWidget(x, y, ww, hh, borderRadius, u8g2Fonts, titleFont, contentFont);
    for (JsonObjectConst m : w["monitors"].as<JsonArrayConst>()) {
      const char* monType = m["type"] | "";
      if (!strcmp(monType, "nba")) {
        monitor->addMonitor(new NbaMonitor(std::string(m["team"] | "???"), m["id"] | -1 , sharedClientSecure));
      }
      else if (!strcmp(monType, "stock")) {
        monitor->addMonitor(new TradingMonitor(std::string(m["ticker"] | "???"), sharedClientSecure));
      } else {
        Serial.printf("Unknown monitor type: %s\n", monType);
      }
    }
    return monitor;
  }
  if (!strcmp(type, "todo"))    return new TodoWidget(x, y, ww, hh, borderRadius, u8g2Fonts, sharedClient, titleFont, contentFont);
  if (!strcmp(type, "calendar"))    return new CalendarWidget(x, y, ww, hh, borderRadius, u8g2Fonts, sharedClientSecure, titleFont, contentFont);
  if (!strcmp(type, "ip"))    return new IpWidget(x, y, ww, hh, borderRadius, u8g2Fonts, titleFont, contentFont);
  if (!strcmp(type, "weather-forecast"))    return new WeatherForecastWidget(x, y, ww, hh, borderRadius, u8g2Fonts, sharedClientSecure, titleFont, contentFont);
  if (!strcmp(type, "news"))    return new NewsWidget(x, y, ww, hh, borderRadius, u8g2Fonts, sharedClientSecure, titleFont, contentFont, std::string(w["category"] | "technology"));
  if (!strcmp(type, "group")) {
    std::vector<BaseWidget*> groupWidgets;
    for (JsonObjectConst m : w["widgets"].as<JsonArrayConst>()) {
      if (BaseWidget* bw = makeWidget(m, borderRadius)) groupWidgets.push_back(bw);
    }
    return new WidgetGroup(borderRadius, u8g2Fonts, groupWidgets);
  }

  return nullptr;
}
static char defaultTitleFont[32] = "helvB18";
static char defaultContentFont[32] = "helvB12";
bool buildWidgets(const JsonDocument& doc) {
  strlcpy(defaultTitleFont, doc["default-title-font"] | "helvB18", sizeof(defaultTitleFont));
  strlcpy(defaultContentFont, doc["default-content-font"] | "helvB12", sizeof(defaultContentFont));
  unsigned long refreshMinutes = doc["refresh-minutes"] | 30UL;
  if (refreshMinutes == 0) refreshMinutes = 30UL;
  defaultUpdateInterval = refreshMinutes * 60UL * 1000UL;
  JsonArrayConst arr = doc["widgets"].as<JsonArrayConst>();
  if (arr.isNull()) return false;

  for (JsonObjectConst w : arr) {
    if (BaseWidget* bw = makeWidget(w, doc["border-radius"] | 0)) widgets.push_back(bw);
    else Serial.printf("Unknown widget type: %s\n", (const char*)(w["type"] | "?"));
  }
  return !widgets.empty();
}
