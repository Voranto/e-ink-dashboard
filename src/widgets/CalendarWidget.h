#pragma once
#include <Fonts/FreeSans9pt7b.h>
#include "BaseWidget.h"
#include <HTTPClient.h>
#include "secrets.h"
#include <ArduinoJson.h>
#include "utils/stringUtils.h"
#include "utils/timeUtils.h"
#include <esp32_cert_bundle.h>

#define OVERFLOW_BUFFER_HEIGHT 15
struct CalendarEvent {
  time_t startEpoch;
  bool isAllDay;
  std::string summary;
};

class CalendarWidget : public BaseWidget {
  private:
    std::vector<CalendarEvent> events;
    std::string title = "Calendar";

    WiFiClientSecure& client;
    std::vector<std::string> urls = CALENDAR_ICS_URLS;

  public:
    CalendarWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius, U8G2_FOR_ADAFRUIT_GFX& u8g2Ref, WiFiClientSecure& sharedClient, const char* titleFont, const char* contentFont)
      : BaseWidget(topLeftCornerX, topLeftCornerY, width, height, borderRadius, u8g2Ref, defaultUpdateInterval, titleFont, contentFont), client(sharedClient) {
      }
    
    bool fetchData() override {
      time_t now;
      time(&now);
      struct tm todayTm;
      localtime_r(&now, &todayTm);
      todayTm.tm_hour = 0;
      todayTm.tm_min = 0;
      todayTm.tm_sec = 0;
      time_t startOfToday = mktime(&todayTm);

      std::vector<CalendarEvent> upcoming;
      upcoming.reserve(6);
      bool anySuccess = false;

      auto keepEvent = [&](CalendarEvent& ev) {
        if (ev.startEpoch < startOfToday || ev.summary.empty()) return;
        upcoming.push_back(std::move(ev));
        std::sort(upcoming.begin(), upcoming.end(),
                  [](const CalendarEvent& a, const CalendarEvent& b) { return a.startEpoch < b.startEpoch; });
        if (upcoming.size() > 5) upcoming.pop_back();
      };
    
      for (const std::string& url : urls) {
        HTTPClient http;
        HttpGuard guard{http, client};
        http.setReuse(false);
        http.useHTTP10(true);
        http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
        http.setTimeout(10000);
        http.begin(client, url.c_str());
        http.setUserAgent("Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
        http.addHeader("Accept", "text/calendar");
    
        int httpCode = http.GET();
        if (httpCode != HTTP_CODE_OK) {
          Serial.printf("Calendar HTTP Error: %d (%s)\n", httpCode, http.errorToString(httpCode).c_str());
          continue;
        }
        anySuccess = true;
    
        WiFiClient* stream = http.getStreamPtr();
        bool inEvent = false;
        CalendarEvent currentEvent;
        std::string lastField;
        unsigned long deadline = millis() + 15000;
    
        while ((stream->connected() || stream->available()) && millis() < deadline) {
          if (!stream->available()) { delay(1); continue; }   // data may still be arriving
          String rawLine = stream->readStringUntil('\n');
          rawLine = trimRight(rawLine, "\r");
          std::string line(rawLine.c_str());
          if (line.empty()) continue;
    
          if (line[0] == ' ') {
            if (inEvent && lastField == "SUMMARY") currentEvent.summary += line.substr(1);
            continue;
          }
    
          if (line == "BEGIN:VEVENT") {
            inEvent = true;
            currentEvent = {0, false, ""};
            lastField = "";
          } else if (line == "END:VEVENT") {
            if (inEvent) keepEvent(currentEvent);
            inEvent = false;
          } else if (inEvent) {
            if (line.rfind("DTSTART", 0) == 0) {
              size_t colon = line.find(':');
              if (colon != std::string::npos)
                currentEvent.startEpoch = parseIcsDateTime(line.substr(colon + 1), currentEvent.isAllDay);
              lastField = "DTSTART";
            } else if (line.rfind("SUMMARY:", 0) == 0) {
              currentEvent.summary = line.substr(8);
              size_t pos = 0;
              while ((pos = currentEvent.summary.find("\\,", pos)) != std::string::npos) {
                currentEvent.summary.replace(pos, 2, ",");
                pos += 1;
              }
              lastField = "SUMMARY";
            } else {
              lastField = "";
            }
          }
        }
      }
    
      if (!anySuccess) {
        CalendarEvent errorEvent = {static_cast<std::time_t>(-1) , true, "ERROR"};
        this->events = {errorEvent};
        return true;
      }
      events = std::move(upcoming);
      return true;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      u8g2.setFont(findFont(titleFont, TITLE_TEXT_FONT));
      drawCenteredText(this->title.c_str(), topLeftCornerY + 30);

      u8g2.setFont(findFont(contentFont, NORMAL_TEXT_FONT));
      int16_t cursorY = topLeftCornerY + 38;

      if (events.empty()) {
        gfx.drawLine(topLeftCornerX, cursorY, topLeftCornerX + width, cursorY, 0x0000);
        drawCenteredText("No upcoming events", cursorY + 24);
        return;
      }

      const uint16_t maxTextWidth = width - 16;
      const int16_t lineHeight = 20;
      const int16_t bottomLimit = topLeftCornerY + height - 10;

      for (const CalendarEvent& ev : events) {
        if (cursorY + 36 > topLeftCornerY + height) break;

        gfx.drawLine(topLeftCornerX, cursorY, topLeftCornerX + width, cursorY, 0x0000);
        
        std::string label;
        if (ev.startEpoch == static_cast<std::time_t>(-1)) {
          label = ev.summary;
        }
        else {
          struct tm evTm;
          localtime_r(&ev.startEpoch, &evTm);
          char prefix[20];
          if (ev.isAllDay) {
            strftime(prefix, sizeof(prefix), "%d.%m. ", &evTm);
          } else {
            strftime(prefix, sizeof(prefix), "%d.%m. %H:%M ", &evTm);
          }
          label = std::string(prefix) + ev.summary;
        }
        std::vector<std::string> wrappedLines = wrapText(u8g2, label, maxTextWidth);
        int16_t textY = cursorY + 22;
        int16_t blockHeight = 12 + (wrappedLines.size() * lineHeight);

        // Add a bit of buffer so that "..." doesn't get squeezed
        if (cursorY + blockHeight + OVERFLOW_BUFFER_HEIGHT > bottomLimit) {
          drawCenteredText("...More...", textY);
          break;
        }
        for (const std::string& line : wrappedLines) {
          drawCenteredText(line.c_str(), textY);
          textY += lineHeight;
        }
        cursorY += blockHeight;
      }
      gfx.drawLine(topLeftCornerX, cursorY, topLeftCornerX + width, cursorY, 0x0000);
    }
    
};