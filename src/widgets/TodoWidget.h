#pragma once
#include "BaseWidget.h"
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeSans12pt7b.h>
#include <string>
#include "secrets.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "utils/stringUtils.h"
class TodoWidget : public BaseWidget {
  private:
    std::vector<std::string> todos;
    std::string title = "To Do's";

    HTTPClient http;
    std::string url = TODO_URL;
    WiFiClient& client;
    
  public:
    TodoWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius, WiFiClient& sharedClient)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, defaultUpdateInterval),  client(sharedClient) {}
    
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
        Serial.printf("HTTP Error: %d (%s)\n", httpCode, http.errorToString(httpCode).c_str());
        http.end();
      }
      
      return false;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      gfx.setTextColor(0x0000);
      gfx.setFont(&FreeSans12pt7b);
      drawCenteredText(gfx, this->title.c_str(), topLeftCornerY + 25);

      gfx.setFont(&FreeSans9pt7b);
      gfx.setTextSize(1);
      int16_t cursorY = topLeftCornerY + 38;
      const uint16_t maxTextWidth = width - 16;
      const int16_t lineHeight = 20;
      const int16_t bottomLimit = topLeftCornerY + height - 10;

      for (const std::string& todo : todos) {
        std::vector<std::string> wrappedLines = wrapText(gfx, todo, maxTextWidth);
        if (wrappedLines.empty()) continue;

        int16_t blockHeight = 12 + (wrappedLines.size() * lineHeight);
        if (cursorY + blockHeight > bottomLimit) {
          break;
        }

        gfx.drawLine(topLeftCornerX, cursorY, topLeftCornerX + width, cursorY, 0x0000);

        int16_t textY = cursorY + 22;
        for (const std::string& line : wrappedLines) {
          drawCenteredText(gfx, line.c_str(), textY);
          textY += lineHeight;
        }

        cursorY += blockHeight;
      }

      gfx.drawLine(topLeftCornerX, cursorY, topLeftCornerX + width, cursorY, 0x0000);
    }
};