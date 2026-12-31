#pragma once
#include "BaseWidget.h"
#include <Fonts/FreeSans9pt7b.h>
#include "secrets.h"

class NameWidget : public BaseWidget {
  std::string displayName;
  public:
    NameWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius, U8G2_FOR_ADAFRUIT_GFX& u8g2Ref, std::string name, const char* titleFont, const char* contentFont)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, u8g2Ref, defaultUpdateInterval, titleFont, contentFont) {
        this->displayName = name;
      }
    
    bool fetchData() override {
      return false;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      u8g2.setFont(findFont(contentFont, NORMAL_TEXT_FONT));
      
      drawCenteredText(displayName.c_str(), topLeftCornerY + height / 2 + 5);
    }
};