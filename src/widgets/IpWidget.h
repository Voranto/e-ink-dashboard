#pragma once
#include <Fonts/FreeSans9pt7b.h>
#include "BaseWidget.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <WiFi.h>
class IpWidget : public BaseWidget {
  private:
    String ip;

  public:
    IpWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius, U8G2_FOR_ADAFRUIT_GFX& u8g2Ref, const char* titleFont, const char* contentFont)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, u8g2Ref, defaultUpdateInterval, titleFont, contentFont) {
      }
    
    bool fetchData() override {
      if (WiFi.status() != WL_CONNECTED) {
        ip = "Error";
        // True because we want to change it to error
        return true;
      }
      String newIp = WiFi.localIP().toString();
      if (ip == newIp) {
        return false;
      }
      ip = newIp;

      return true;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      u8g2.setFont(findFont(contentFont, NORMAL_TEXT_FONT));
      Serial.print("Content font for ip widget: ");
      Serial.println(contentFont);
      drawCenteredText(ip.c_str(),  topLeftCornerY + height / 2 + 5);
    }
};