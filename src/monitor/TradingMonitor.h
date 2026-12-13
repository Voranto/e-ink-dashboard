#pragma once
#include "BaseMonitor.h"
#include <Fonts/FreeSans9pt7b.h>
#include "secrets.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <format>

class TradingMonitor : public BaseMonitor {
  private:
    std::string ticker;
    std::string url = "https://finnhub.io/api/v1/quote";
    float currentPrice = 0.0f;
    float percentChange = 0.0f;
    bool hasData = false;

    WiFiClientSecure& client;
    HTTPClient http;

  public:
  TradingMonitor(std::string ticker, WiFiClientSecure& sharedClient) : client(sharedClient) {
      this->ticker = ticker;
      client.setCACertBundle(x509_crt_bundle, x509_crt_bundle_len);
    }
    
    bool update() override {
      std::string endpoint = url + "?symbol=" + this->ticker + "&token=" + FINNHUB_API_KEY;
      http.setReuse(false);
      http.begin(client, endpoint.c_str());
      int httpCode = http.GET();
      if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        http.end();
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, payload);
    
        if (!error) {
          
          currentPrice = doc["c"];
          percentChange = doc["dp"];
          hasData = true;
          return true;
        } else {
          Serial.println("Stock not found or JSON parse error.");
        }
    
      } else {
        Serial.printf("Trading HTTP Error: %d (%s)\n", httpCode, http.errorToString(httpCode).c_str());
        http.end();
      }
      hasData = false;
      return false;
    }

    std::string getInfo() override {
      if (!hasData) {
        return "Error updating";
      }
      return std::format("{}: {:.2f} ({:+.2f}%)", ticker, currentPrice, percentChange);
    }
};