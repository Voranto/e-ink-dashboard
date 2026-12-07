#pragma once
#include "BaseWidget.h"
#include <Fonts/FreeSans9pt7b.h>
#include <HTTPClient.h>
#include "secrets.h"
#include <ArduinoJson.h>
// Every 30 minutes
int updateInterval = 1000 * 60 * 30;

class WeatherWidget : public BaseWidget {
  private:
    int lastTemp = -1;
    char tempStr[24] = "";
    std::string iconSrc;

    HTTPClient http;
    std::string url = "https://api.openweathermap.org/data/4.0/onecall/current?lat=" + std::to_string(LATITUDE) + 
                  "&lon=" + std::to_string(LONGITUDE) + "&units=metric" +
                  "&appid=" + WEATHER_API_KEY;

  public:
    WeatherWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius = 0)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, updateInterval) {
        http.begin("https://api.openweathermap.org/data/4.0/onecall/current?lat={lat}&lon={lon}&appid={API key}");
      }
    
    bool fetchData() override {
      int httpCode = http.GET();
      if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();          
        http.end();
        
        JsonDocument doc;                
        DeserializationError error = deserializeJson(doc, payload);
        
        if (!error) {
          float temperature = doc["data"]["temp"];
          int currentTempInt = static_cast<int>(round(temperature));

          if (lastTemp == currentTempInt) {
            return false;
          }
          lastTemp = currentTempInt;
          Serial.println(temperature);
          return true;
        } else {
          Serial.print("JSON Error: ");
          Serial.println(error.c_str());
        }
      } else {
        http.end();
      }
      
      return false;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      gfx.setTextColor(0x0000);
      gfx.setFont(&FreeSans9pt7b);
      gfx.setTextSize(1);

      snprintf(tempStr, sizeof(tempStr), "Outdoor Temp: %d ºC", lastTemp);
      
      drawCenteredText(gfx, tempStr, topLeftCornerY + height / 2 + 5);
    }
};