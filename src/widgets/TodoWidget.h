#pragma once
#include "BaseWidget.h"
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeSans12pt7b.h>
#include <string>
#include "secrets.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "utils/stringUtils.h"

#define OVERFLOW_BUFFER_HEIGHT 15
class TodoWidget : public BaseWidget {
  private:
    std::vector<std::string> todos;
    std::string title = "To Do's";

    HTTPClient http;
    std::string url = TODO_URL;
    WiFiClient& client;
    
  public:
    TodoWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius, U8G2_FOR_ADAFRUIT_GFX& u8g2Ref, WiFiClient& sharedClient, const char* titleFont, const char* contentFont)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, u8g2Ref, defaultUpdateInterval, titleFont, contentFont),  client(sharedClient) {}
    
    bool fetchData() override {
      http.begin(client, url.c_str());
      int httpCode = http.GET();
      if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();          
        http.end();
        
        std::vector<std::string> newTodos = splitLines(std::string(payload.c_str()));
        if (newTodos.size() != todos.size()) {
          todos = newTodos;
          return true;
        }
        bool different = false;
        for (int i = 0; i < newTodos.size(); i++) {
          if (newTodos[i] != todos[i]) {
            different = true;
            break;
          }
        }
        todos = newTodos;
        return !different;
        
      } else {
        Serial.printf("TODO's HTTP Error: %d (%s)\n", httpCode, http.errorToString(httpCode).c_str());
        this->todos = {"Error"};
        http.end();
        return true;
      }
      
      return false;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      u8g2.setFont(findFont(titleFont, TITLE_TEXT_FONT));
      drawCenteredText(this->title.c_str(), topLeftCornerY + 30);

      u8g2.setFont(findFont(contentFont, NORMAL_TEXT_FONT));
      int16_t cursorY = topLeftCornerY + 38;
      const uint16_t maxTextWidth = width - 16;
      const int16_t lineHeight = 20;
      const int16_t bottomLimit = topLeftCornerY + height - 10;

      for (const std::string& todo : todos) {
        std::vector<std::string> wrappedLines = wrapText(u8g2, todo, maxTextWidth);
        if (wrappedLines.empty()) continue;

        int16_t blockHeight = 12 + (wrappedLines.size() * lineHeight);
        int16_t textY = cursorY + 22;
        if (cursorY + blockHeight + OVERFLOW_BUFFER_HEIGHT > bottomLimit) {
          drawCenteredText("...More...", textY);
          break;
        }

        gfx.drawLine(topLeftCornerX, cursorY, topLeftCornerX + width, cursorY, 0x0000);

        
        for (const std::string& line : wrappedLines) {
          drawCenteredText(line.c_str(), textY);
          textY += lineHeight;
        }

        cursorY += blockHeight;
      }

      gfx.drawLine(topLeftCornerX, cursorY, topLeftCornerX + width, cursorY, 0x0000);
    }
};