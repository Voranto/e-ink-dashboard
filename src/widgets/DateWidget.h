#pragma once
#include "BaseWidget.h"
#include <Fonts/FreeSans9pt7b.h>

class DateWidget : public BaseWidget {
  private:
    int lastDay = -1;
    char dateStr[24] = "";

  public:
    DateWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius, U8G2_FOR_ADAFRUIT_GFX& u8g2Ref, const char* titleFont, const char* contentFont)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, u8g2Ref,  defaultUpdateInterval, titleFont, contentFont) {}
    
    bool fetchData() override {
      struct tm timeinfo;
      if (!getLocalTime(&timeinfo)) {
        snprintf(dateStr, sizeof(dateStr), "ERROR");
        return true;
      }
      // Only mark dirty when the calendar day changes!
      if (timeinfo.tm_yday == lastDay) return false;

      lastDay = timeinfo.tm_yday;
      strftime(dateStr, sizeof(dateStr), "%d / %m / %Y", &timeinfo);
      return true;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      u8g2.setFont(findFont(contentFont, NORMAL_TEXT_FONT));
      
      drawCenteredText(dateStr, topLeftCornerY + height / 2 + 5);
    }
};