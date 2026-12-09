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
#include "widgets/MonitoringWidget.h"
#include "widgets/TodoWidget.h"
#include "monitor/NbaMonitor.h"
#include "monitor/TradingMonitor.h"

// Pins: SCK=13, MOSI=14, CS=15, RST=12, DC=11, BUSY=10
GxEPD2_BW<GxEPD2_750_T7, GxEPD2_750_T7::HEIGHT> display(
  GxEPD2_750_T7(15, 11, 12, 10)
);

WiFiClientSecure sharedClientSecure;
WiFiClient sharedClient;

int16_t defaultBorderRadius = 5;

// Display name in pixels
int16_t NAME_WIDTH = 200;
NameWidget nameWidget(1, 1, NAME_WIDTH, 40, defaultBorderRadius);
DateWidget dateWidget(NAME_WIDTH + 2, 1, 130, 40, defaultBorderRadius);
WeatherWidget weatherWidget(NAME_WIDTH + 134, 1, 90, 40, defaultBorderRadius, sharedClientSecure);
MonitoringWidget monitoringWidget(1,42, 250 ,300, defaultBorderRadius);

NbaMonitor sasMonitor("SAS", sharedClientSecure);
NbaMonitor gswMonitor("GSW", sharedClientSecure);

TradingMonitor nvdaMonitor("NVDA", sharedClientSecure);
TradingMonitor anthropicMonitor("ANT", sharedClientSecure);
TradingMonitor googleMonitor("GOOGL", sharedClientSecure);
TradingMonitor microsoftMonitor("MSFT", sharedClientSecure);

TodoWidget todoWidget(253, 42, 250, 300, defaultBorderRadius, sharedClient);

BaseWidget* widgets[] = { &dateWidget, &nameWidget, &weatherWidget, &monitoringWidget, &todoWidget};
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

  initWIFI();

  initTime();

  sharedClientSecure.setCACertBundle(x509_crt_bundle, x509_crt_bundle_len);

  monitoringWidget.addMonitor(&sasMonitor);
  monitoringWidget.addMonitor(&gswMonitor);
  monitoringWidget.addMonitor(&nvdaMonitor);
  monitoringWidget.addMonitor(&anthropicMonitor);
  monitoringWidget.addMonitor(&googleMonitor);
  monitoringWidget.addMonitor(&microsoftMonitor);

  SPI.begin(13, -1, 14, 15);
  display.init(115200, true, 20, false);
  display.setRotation(0);
}

void loop()
{
  unsigned long now = millis();
  bool anyDirty = false;

  for (size_t i = 0; i < WIDGET_COUNT; i++) {
    if (widgets[i]->tick(now)) {
      anyDirty = true;
    }
  }

  // Only refresh the physical screen if at least one widget's data changed
  if (anyDirty) {
    redrawDashboard();
  }

  delay(5000);
}
