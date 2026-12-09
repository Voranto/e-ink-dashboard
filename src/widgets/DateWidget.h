#pragma once
#include "BaseWidget.h"
#include <Fonts/FreeSans9pt7b.h>

class DateWidget : public BaseWidget {
  private:
    int lastDay = -1;
    char dateStr[24] = "";

  public:
    DateWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius = 0)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, defaultUpdateInterval) {}
    
    bool fetchData() override {
      struct tm timeinfo;
      if (!getLocalTime(&timeinfo)) return false;

      // Only mark dirty when the calendar day changes!
      if (timeinfo.tm_yday == lastDay) return false;

      lastDay = timeinfo.tm_yday;
      strftime(dateStr, sizeof(dateStr), "%d / %m / %Y", &timeinfo);
      return true;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      gfx.setTextColor(0x0000);
      gfx.setFont(&FreeSans9pt7b);
      gfx.setTextSize(1);
      
      drawCenteredText(gfx, dateStr, topLeftCornerY + height / 2 + 5);
    }
};