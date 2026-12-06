#pragma once
#include "BaseWidget.h"
#include <Fonts/FreeSans9pt7b.h>
#include "secrets.h"

class NameWidget : public BaseWidget {
  public:
    NameWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius = 0)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, 30000) {}
    
    bool fetchData() override {
      return false;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      gfx.setTextColor(0x0000);
      gfx.setFont(&FreeSans9pt7b);
      gfx.setTextSize(1);
      
      drawCenteredText(gfx, DISPLAY_NAME, topLeftCornerY + height / 2 + 5);
    }
};