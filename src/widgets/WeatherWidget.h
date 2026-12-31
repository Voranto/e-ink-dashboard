#pragma once
#include <Fonts/FreeSans9pt7b.h>
#include "BaseWidget.h"
#include <HTTPClient.h>
#include "secrets.h"
#include <ArduinoJson.h>
#include <optional>
#include "utils/weatherUtils.h"

class WeatherWidget : public BaseWidget {
  private:
    std::optional<int> lastTemp = std::nullopt;
    char tempStr[24] = "";
    std::string iconSrc;

    WiFiClientSecure& client;
    std::string url = "https://api.openweathermap.org/data/2.5/weather?lat=" + std::to_string(LATITUDE) + 
                  "&lon=" + std::to_string(LONGITUDE) + "&units=metric" +
                  "&appid=" + WEATHER_API_KEY;

  public:
    WeatherWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius, U8G2_FOR_ADAFRUIT_GFX& u8g2Ref, WiFiClientSecure& sharedClient, const char* titleFont, const char* contentFont)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, u8g2Ref, defaultUpdateInterval, titleFont, contentFont), client(sharedClient) {
      }
    
    bool fetchData() override {
      HTTPClient http;
      http.setReuse(false);
      http.begin(client, url.c_str());

      http.setUserAgent("Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
      http.addHeader("Accept", "application/json");
      int httpCode = http.GET();
      if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();          
        http.end();
        
        JsonDocument doc;                
        DeserializationError error = deserializeJson(doc, payload);
        
        if (!error) {
          float temperature = doc["main"]["temp"];
          int currentTempInt = static_cast<int>(round(temperature));
          const char* iconPtr = doc["weather"][0]["icon"] | "01d";
          std::string icon(iconPtr);

          if (lastTemp == currentTempInt && icon == iconSrc) {
            return false;
          }
          lastTemp = currentTempInt;
          iconSrc = icon;
          return true;
        } else {
          Serial.print("JSON Error: ");
          Serial.println(error.c_str());
          lastTemp = std::nullopt;
          iconSrc.clear();
          return true;
        }
      } else {
        Serial.printf("Weather HTTP Error: %d (%s)\n", httpCode, http.errorToString(httpCode).c_str());
        lastTemp = std::nullopt;
        iconSrc.clear();
        http.end();
        return true;
      }
      
      return false;
    }

    void drawIcon(Adafruit_GFX& gfx) {
      for (const auto& entry : WeatherIcons32::iconTable) {
        if (iconSrc == entry.code) {
          gfx.drawXBitmap(
            topLeftCornerX + 6,
            topLeftCornerY + 2,
            entry.bits,
            entry.width,
            entry.height,
            0x0000
          );
          return;
        }
      }    
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      u8g2.setFont(findFont(contentFont, NORMAL_TEXT_FONT));   
      if (lastTemp.has_value()) {
        snprintf(tempStr, sizeof(tempStr), "%d °C", *lastTemp);
      } else {
        snprintf(tempStr, sizeof(tempStr), "ERR");
      }
      drawOffsetText(tempStr, topLeftCornerY + height / 2 + 5, 16);

      drawIcon(gfx);
    }
};