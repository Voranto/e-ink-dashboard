#pragma once
#include "BaseWidget.h"
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeSans12pt7b.h>

#include <HTTPClient.h>
#include "secrets.h"
#include "monitor/BaseMonitor.h"

class MonitoringWidget : public BaseWidget {
  private:
    std::vector<BaseMonitor*> monitors;
    std::string title = "Monitoring";
  public:
      MonitoringWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius = 0)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, defaultUpdateInterval) {
      }
    
    bool fetchData() override {
      bool allOk = true;
      for (BaseMonitor* monitor : monitors) {
        if (!monitor->update()) {
          allOk = false;
        }
        delay(1000);
      }
      return allOk;
    }

    void addMonitor(BaseMonitor* monitor) {
      if (monitor != nullptr) {
        monitors.push_back(monitor);
      }
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      gfx.setTextColor(0x0000);
      gfx.setFont(&FreeSans12pt7b);
      drawCenteredText(gfx, this->title.c_str(), topLeftCornerY + 25);

      gfx.setFont(&FreeSans9pt7b);
      gfx.setTextSize(1);
      int16_t cursorY = topLeftCornerY + 38; 

      for (BaseMonitor* monitor : monitors) {
        gfx.drawLine(topLeftCornerX, cursorY, topLeftCornerX + width, cursorY, 0x0000);

        drawCenteredText(gfx, monitor->getInfo().c_str(), cursorY + 24);
        cursorY += 36;
      }
      gfx.drawLine(topLeftCornerX, cursorY, topLeftCornerX + width, cursorY, 0x0000);
    }
};