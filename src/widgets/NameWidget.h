#pragma once
#include "BaseWidget.h"
#include <Fonts/FreeSans9pt7b.h>
#include "secrets.h"

class NameWidget : public BaseWidget {
  public:
    NameWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius, U8G2_FOR_ADAFRUIT_GFX& u8g2Ref)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, u8g2Ref, 30000) {}
    
    bool fetchData() override {
      return false;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      u8g2.setFont(NORMAL_TEXT_FONT);
      
      drawCenteredText(DISPLAY_NAME, topLeftCornerY + height / 2 + 5);
    }
};