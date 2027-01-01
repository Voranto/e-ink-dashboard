#pragma once
#include <Fonts/FreeSans9pt7b.h>
#include "BaseWidget.h"
#include <HTTPClient.h>
#include "secrets.h"
#include <ArduinoJson.h>
#include "widgets/WeatherWidget.h"
#include <ctime>
#include <map>
#include "utils/stringUtils.h"
#define OVERFLOW_BUFFER_HEIGHT 15

// Should be a horizontal widget //150x800?
class NewsWidget : public BaseWidget {
  private:
    std::string title = "News";
    std::string category;
    int articleCount = 3;

    std::vector<std::string> articleTitles;

    WiFiClientSecure& client;
    std::string url;

  public:
  NewsWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius, U8G2_FOR_ADAFRUIT_GFX& u8g2Ref, WiFiClientSecure& sharedClient, const char* titleFont, const char* contentFont, std::string category)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, u8g2Ref, defaultUpdateInterval, titleFont, contentFont), client(sharedClient) {
        this->category = category;
        const std::string techQuery =
            "%28AI%20OR%20Linux%20OR%20kernel%20OR%20CVE%20OR%20vulnerability%20OR%20GPU%20OR%20chip%20OR%20outage%20OR%20breach%20OR%20release%29"
            "%20NOT%20%28coupon%20OR%20deal%20OR%20gift%29";

        if (this->category == "technology" || this->category == "wire") {
          url = "https://gnews.io/api/v4/search?q=" + techQuery +
                "&in=title&lang=en&sortby=publishedAt&max=" + std::to_string(articleCount) +
                "&apikey=" + GNEWS_API_KEY;
        } else {
          url = "https://gnews.io/api/v4/top-headlines?category=" + this->category +
                "&lang=en&max=" + std::to_string(articleCount) +
                "&apikey=" + GNEWS_API_KEY;
        }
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
        
        JsonArrayConst list = doc["articles"].as<JsonArrayConst>();
        if (error || list.isNull()) {
          articleTitles.clear();
          return true;
        }
        bool refetch = articleTitles.size() != articleCount;
        if (refetch)
          articleTitles.clear();
        bool hasChanged = false;
        for (int i = 0; i < articleCount; i++) {
          if (refetch)
            articleTitles.emplace_back(std::string(list[i]["title"]));
          else {
            if (list[i]["title"] != articleTitles[i])
              hasChanged = true;
            articleTitles[i] = std::string(list[i]["title"]);
          }
        }
        if (refetch)
          return true;
        return hasChanged;
      }
      http.end();
      this->articleTitles = {"ERROR"};
      return true;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      const int16_t padX = 10;
            const int16_t headerY = topLeftCornerY + 20;
      u8g2.setFont(findFont(titleFont, TITLE_TEXT_FONT));
      u8g2.setCursor(topLeftCornerX + padX, headerY + 2);
      u8g2.print("NEWS");

      // Right-side category pill
      const char* tag = category.empty() ? "TECH" : category.c_str();
      const int16_t tagW = u8g2.getUTF8Width(tag) + 10;
      gfx.drawRect(topLeftCornerX + width - padX - tagW, topLeftCornerY + 6, tagW, 17, 0x0000);
      u8g2.setFont(findFont(contentFont, NORMAL_TEXT_FONT));
      u8g2.setCursor(topLeftCornerX + width - padX - tagW + 5, headerY - 1);
      u8g2.print(tag);

      gfx.drawLine(topLeftCornerX + 6, topLeftCornerY + 27, topLeftCornerX + width - 6, topLeftCornerY + 27, 0x0000);

      if (articleTitles.empty()) {
        drawCenteredText("No breaking tech items", topLeftCornerY + height / 2 + 12);
        return;
      }

      const int16_t rowStartY = topLeftCornerY + 46;
      const int16_t rowStep = 25;
      const int16_t maxRows = (topLeftCornerY + height - 6 - rowStartY) / rowStep + 1;
      const int16_t maxLineW = width - (padX * 2) - 24;

      for (int i = 0; i < static_cast<int>(articleTitles.size()) && i < maxRows; i++) {
        const int16_t y = rowStartY + i * rowStep;
        gfx.fillRect(topLeftCornerX + padX + 4, y - 6, 5, 5, 0x0000);

        std::string line = articleTitles[i];
        while (!line.empty() && u8g2.getUTF8Width((line + "...").c_str()) > maxLineW) {
          line.pop_back();
        }
        if (line != articleTitles[i]) line += "...";

        u8g2.setCursor(topLeftCornerX + padX + 22, y);
        u8g2.print(line.c_str());
      }
    }

};