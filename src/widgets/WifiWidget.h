#pragma once
#include <Fonts/FreeSans9pt7b.h>
#include "BaseWidget.h"
#include <HTTPClient.h>
#include "secrets.h"
#include <ArduinoJson.h>
#include <WiFi.h>
#include "icons/wifi/wifi.xbm"
class WifiWidget : public BaseWidget {
  private:
    bool hasConnection = false;

  public:
    WifiWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius, U8G2_FOR_ADAFRUIT_GFX& u8g2Ref, const char* titleFont, const char* contentFont)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, u8g2Ref, defaultUpdateInterval, titleFont, contentFont) {
      }
    bool hasInternetConnection() {
      if (WiFi.status() != WL_CONNECTED) {
        return false;
      }
      HTTPClient http;
      http.setConnectTimeout(3000);
      http.begin("http://gstatic.com");
      
      int httpCode = http.GET();
      http.end();

      return (httpCode > 0 && httpCode < 400);
    }
    
    bool fetchData() override {
      bool newValue = hasInternetConnection();
      if (newValue == hasConnection) {
        return false;
      }
      hasConnection = newValue;
      return true;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      if (hasConnection) {
        gfx.drawXBitmap(
          topLeftCornerX + 6,
          topLeftCornerY + 2,
          wifi_connected_bits,
          wifi_connected_width,
          wifi_connected_height,
          0x0000
        );
      } else {
        gfx.drawXBitmap(
          topLeftCornerX + 6,
          topLeftCornerY + 2,
          wifi_disconnected_bits,
          wifi_disconnected_width,
          wifi_disconnected_height,
          0x0000
        );
      }
    }
};