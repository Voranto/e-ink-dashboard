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


// Display name in pixels
int16_t NAME_WIDTH = 200;
NameWidget nameWidget(1, 1, NAME_WIDTH, 40, defaultBorderRadius,u8g2Fonts);
DateWidget dateWidget(NAME_WIDTH + 2, 1, 130, 40,defaultBorderRadius, u8g2Fonts);
WeatherWidget weatherWidget(NAME_WIDTH + 134, 1, 90, 40, defaultBorderRadius,u8g2Fonts, sharedClientSecure);
IndoorTempWidget indoorTempWidget(NAME_WIDTH + 226, 1, 260, 40, defaultBorderRadius,u8g2Fonts , dht);
WifiWidget wifiWidget(NAME_WIDTH + 488, 1, 100, 40, defaultBorderRadius, u8g2Fonts);

MonitoringWidget monitoringWidget(1,42, 250 ,300, defaultBorderRadius, u8g2Fonts);

NbaMonitor sasMonitor("SAS", sharedClientSecure);
NbaMonitor gswMonitor("GSW", sharedClientSecure);
NbaMonitor phiMonitor("PHI", sharedClientSecure);

TradingMonitor nvdaMonitor("NVDA", sharedClientSecure);
TradingMonitor anthropicMonitor("ANT", sharedClientSecure);
TradingMonitor googleMonitor("GOOGL", sharedClientSecure);
TradingMonitor microsoftMonitor("MSFT", sharedClientSecure);

TodoWidget todoWidget(253, 42, 250, 300, defaultBorderRadius,u8g2Fonts, sharedClient);
CalendarWidget calendarWidget(505, 42, 250, 300, defaultBorderRadius,u8g2Fonts, sharedClientSecure);

BaseWidget* widgets[] = { &dateWidget, &nameWidget, &weatherWidget, &monitoringWidget, &todoWidget, &indoorTempWidget, &calendarWidget, &wifiWidget};
constexpr size_t WIDGET_COUNT = sizeof(widgets) / sizeof(widgets[0]);

void redrawDashboard() {
  display.setFullWindow();
  display.fillScreen(GxEPD_WHITE);

  for (size_t i = 0; i < WIDGET_COUNT; i++) {
    widgets[i]->draw(display);
    widgets[i]->clearDirty();
  }

  display.display();
  display.hibernate();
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

  monitoringWidget.addMonitor(&sasMonitor);
  monitoringWidget.addMonitor(&phiMonitor);
  monitoringWidget.addMonitor(&gswMonitor);
  monitoringWidget.addMonitor(&nvdaMonitor);
  monitoringWidget.addMonitor(&anthropicMonitor);
  monitoringWidget.addMonitor(&googleMonitor);
  monitoringWidget.addMonitor(&microsoftMonitor);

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

  for (size_t i = 0; i < WIDGET_COUNT; i++) {
    if (!isDark && widgets[i]->tick(now, buttonPressed)) {
      anyDirty = true;
    }
  }

  

  // Only refresh the physical screen if at least one widget's data changed
  if ((!isDark && anyDirty) || buttonPressed) {
    redrawDashboard();
  }
  lastRedrawDasboardButton = currentRedrawDasboardButton;

  delay(50);
}
