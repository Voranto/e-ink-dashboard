#pragma once
#include "BaseWidget.h"
#include <Fonts/FreeSans9pt7b.h>
#include <DHT.h>

class IndoorTempWidget : public BaseWidget {
  private:
    int humidity = -1;
    int temp = -1;
    DHT& dht;
    char tempStr[32] = "";

  public:
    IndoorTempWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius, U8G2_FOR_ADAFRUIT_GFX& u8g2Ref, DHT& dht, const char* titleFont, const char* contentFont)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, u8g2Ref, defaultUpdateInterval, titleFont, contentFont), dht(dht) {}
    
    bool fetchData() override {
      int newHumidity = static_cast<int>(round(dht.readHumidity()));
      int newTemperature = static_cast<int>(round(dht.readTemperature()));
      if (newHumidity == humidity && newTemperature == temp)
        return false;
      humidity = newHumidity;
      temp = newTemperature;
      return true;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      u8g2.setFont(findFont(contentFont, NORMAL_TEXT_FONT)); 
      snprintf(tempStr, sizeof(tempStr), "Indoor: %d °C, Humidity: %d%%", temp, humidity);
      drawCenteredText(tempStr, topLeftCornerY + height / 2 + 5);

    }
};