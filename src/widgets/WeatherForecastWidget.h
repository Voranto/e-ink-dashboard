#pragma once
#include <Fonts/FreeSans9pt7b.h>
#include "BaseWidget.h"
#include <HTTPClient.h>
#include "secrets.h"
#include <ArduinoJson.h>
#include "widgets/WeatherWidget.h"
#include <ctime>
#include <map>
// Should be a horizontal widget //150x800?
class WeatherForecastWidget : public BaseWidget {
  private:
    std::string title = "Weather Forecast";
    int forecast_length = 5;

    // Empty array means error
    std::vector<int> tempMax = {};
    std::vector<int> tempMin = {};
    std::vector<std::string> iconSrcs;
    
    std::vector<std::string> dayLabels;
    char tempStr[24] = "";

    WiFiClientSecure& client;
    std::string url = "https://api.openweathermap.org/data/2.5/forecast?lat=" + std::to_string(LATITUDE) + 
                  "&lon=" + std::to_string(LONGITUDE) + "&units=metric" +
                  "&appid=" + WEATHER_API_KEY;

  public:
    WeatherForecastWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius, U8G2_FOR_ADAFRUIT_GFX& u8g2Ref, WiFiClientSecure& sharedClient, const char* titleFont, const char* contentFont)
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
        
        JsonArrayConst list = doc["list"].as<JsonArrayConst>();
        if (error || list.isNull() || list.size() == 0) {
          tempMax.clear(); tempMin.clear(); iconSrcs.clear(); dayLabels.clear();
          return true;
        }

        struct DayBucket {
          float minT = 1e9f;
          float maxT = -1e9f;
          std::string icon = "01d";
          std::string label;
          int score = -1; // prefer midday (~12:00/15:00) icon
        };

        std::map<std::string, DayBucket> days;
        for (JsonObjectConst item : list) {
          const long dt = item["dt"] | 0L;
          if (dt == 0L) continue;

          time_t t = static_cast<time_t>(dt);
          struct tm tmBuf;
          localtime_r(&t, &tmBuf);

          char key[16];
          strftime(key, sizeof(key), "%Y-%m-%d", &tmBuf);

          char dow[8];
          strftime(dow, sizeof(dow), "%a", &tmBuf); // "Thu", "Fri", ...

          const float tMin = item["main"]["temp_min"] | 0.0f;
          const float tMax = item["main"]["temp_max"] | 0.0f;
          const char* icon = item["weather"][0]["icon"] | "01d";

          auto& b = days[key];
          if (b.label.empty()) b.label = dow;
          if (tMin < b.minT) b.minT = tMin;
          if (tMax > b.maxT) b.maxT = tMax;

          const int hourDiff = abs(tmBuf.tm_hour - 12);
          const int score = 24 - hourDiff;
          if (score > b.score) {
            b.score = score;
            b.icon = icon;
          }
        }

        const int count = std::min<int>(forecast_length, static_cast<int>(days.size()));
        if (count == 0) {
          tempMax.clear(); tempMin.clear(); iconSrcs.clear(); dayLabels.clear();
          return true;
        }

        std::vector<int> nextMax, nextMin;
        std::vector<std::string> nextIcons, nextDays;
        nextMax.reserve(count); nextMin.reserve(count); nextIcons.reserve(count); nextDays.reserve(count);

        int i = 0;
        for (const auto& [key, b] : days) {
          if (i++ >= count) break;
          nextMax.push_back(static_cast<int>(round(b.maxT)));
          nextMin.push_back(static_cast<int>(round(b.minT)));
          nextIcons.push_back(b.icon);
          nextDays.push_back(b.label);
        }

        const bool changed = (nextMax != tempMax) || (nextMin != tempMin) || (nextIcons != iconSrcs) || (nextDays != dayLabels);
        tempMax = std::move(nextMax);
        tempMin = std::move(nextMin);
        iconSrcs = std::move(nextIcons);
        dayLabels = std::move(nextDays);
        return changed;
        } else {
        Serial.printf("Weather Forecast HTTP Error: %d (%s)\n", httpCode, http.errorToString(httpCode).c_str());
        tempMax.clear();
        tempMin.clear();
        iconSrcs.clear();
        http.end();
        return true;
      }
      
      return false;
    }

    void drawIcon(Adafruit_GFX& gfx, std::string icon, int x, int y) {
      for (const auto& entry : WeatherIcons64::iconTable) {
        if (icon == entry.code) {
          gfx.drawXBitmap(
            x,
            y,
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
      u8g2.setFont(findFont(titleFont, TITLE_TEXT_FONT));
      drawCenteredText(this->title.c_str(), topLeftCornerY + 30);

      u8g2.setFont(findFont(contentFont, NORMAL_TEXT_FONT));
      if (forecast_length <= 0) {
        drawCenteredText("ERROR", topLeftCornerY + height / 2 - 6);
        return;
      }

      const size_t expected = tempMax.size();
      if (expected == 0 || tempMin.size() != expected || iconSrcs.size() != expected || dayLabels.size() != expected) {
        drawCenteredText("ERROR", topLeftCornerY + height / 2 - 6);
        return;
      }

      const float colWidth = static_cast<float>(this->width) / static_cast<float>(expected);
      const int iconSize = 64;
      const int dayY = topLeftCornerY + 52;
      const int iconY = topLeftCornerY + height / 2 - 10;
      const int textY = iconY + iconSize + 8;

      for (size_t i = 0; i < expected; i++) {
        const int colCenterX = topLeftCornerX + static_cast<int>((i + 0.5f) * colWidth);

        const int dayW = u8g2.getUTF8Width(dayLabels[i].c_str());
        u8g2.setCursor(colCenterX - dayW / 2, dayY);
        u8g2.print(dayLabels[i].c_str());

        drawIcon(gfx, iconSrcs[i], colCenterX - iconSize / 2, iconY);

        snprintf(tempStr, sizeof(tempStr), "%d°/%d°", tempMax[i], tempMin[i]);
        const int textWidth = u8g2.getUTF8Width(tempStr);
        u8g2.setCursor(colCenterX - textWidth / 2, textY);
        u8g2.print(tempStr);
      }

    }

};