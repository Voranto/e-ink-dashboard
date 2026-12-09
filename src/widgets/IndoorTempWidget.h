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
    IndoorTempWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius, DHT& dht)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, defaultUpdateInterval), dht(dht) {}
    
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
      gfx.setTextColor(0x0000);
      gfx.setFont(&FreeSans9pt7b);
      gfx.setTextSize(1);
      snprintf(tempStr, sizeof(tempStr), "Indoor: %d ºC, Humidity: %d%%", temp, humidity);

      drawCenteredText(gfx, tempStr, topLeftCornerY + height / 2 + 5);
    }
};