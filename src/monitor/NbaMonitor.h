#pragma once
#include "BaseMonitor.h"
#include <Fonts/FreeSans9pt7b.h>
#include "secrets.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "utils/timeUtils.h"

// Team names have to be entered as abbreviations (e,g ATL for the Atlanta Hawks)
// Cannot monitor > 5 teams at once
// At startup, it may error because team IDs have to be fetched. Wait 2 minutes, hit redraw dashboard
class NbaMonitor : public BaseMonitor {
  private:
    std::string teamName;
    std::string url = "https://api.balldontlie.io/v1/";
    int teamId = -1;
    WiFiClientSecure& client;
    
    std::string nextGameDateTime;
    std::string nextGameHomeTeam;
    std::string nextGameAwayTeam;
    std::string nextGameStatus;
    bool hasData = false;

  public:
    NbaMonitor(std::string teamName , WiFiClientSecure& sharedClient) : client(sharedClient) {
      this->teamName = teamName;
      client.setCACertBundle(x509_crt_bundle, x509_crt_bundle_len);
    }

    int getTeamId() {
      HTTPClient http;
      http.setReuse(false);
      http.begin(client, (url + "/teams").c_str());
      http.addHeader("Authorization", BALLDONTLIE_API_KEY);
      http.setUserAgent("Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
      http.addHeader("Accept", "application/json");
      int httpCode = http.GET();
      if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        http.end();
    
        // Filter to save RAM on ESP32/ESP8266 (the /teams payload has ~45 teams including historical ones)
        JsonDocument filter;
        filter["data"][0]["id"] = true;
        filter["data"][0]["abbreviation"] = true;
    
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, payload, DeserializationOption::Filter(filter));
    
        if (!error) {
          for (JsonObject team : doc["data"].as<JsonArray>()) {
            const char* abbr = team["abbreviation"];
            if (abbr && strcmp(abbr, teamName.c_str()) == 0) {
              return team["id"];
            }
          }
          Serial.println("Team abbreviation not found.");
        } else {
          Serial.print("JSON Error: ");
          Serial.println(error.c_str());
        }
      } else {
        Serial.printf("NBA HTTP Error: %d (%s)\n", httpCode, http.errorToString(httpCode).c_str());
        http.end();
      }
    
      return -1; // Safe fallback on failure
    }
    
    bool update() override {
      if (this->teamId <= 0) {
        this->teamId = this->getTeamId();
        if (this->teamId <= 0) return false;
      }
      
      
      time_t today = getToday();
      time_t yesterday = today - 86400;
      struct tm utcTm;
      gmtime_r(&yesterday, &utcTm);

      char startDate[16];
      strftime(startDate, sizeof(startDate), "%Y-%m-%d", &utcTm);
      
      std::string endpoint = url + "/games?per_page=2&team_ids[]=" + std::to_string(teamId) + "&start_date=" + startDate;
      HTTPClient http;
      http.setReuse(false);
      http.begin(client, endpoint.c_str());
      http.addHeader("Authorization", BALLDONTLIE_API_KEY);
      http.setUserAgent("Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
      http.addHeader("Accept", "application/json");
      int httpCode = http.GET();
      if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        http.end();

        JsonDocument filter;
        filter["data"][0]["datetime"] = true;
        filter["data"][0]["status"] = true;
        filter["data"][0]["home_team"]["abbreviation"] = true;
        filter["data"][0]["visitor_team"]["abbreviation"] = true;

        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, payload, DeserializationOption::Filter(filter));
    
        if (!error && doc["data"].size() > 0) {
          for (JsonObject game : doc["data"].as<JsonArray>()) {
            const char* status = game["status"] | "";
            // Skip already finished games from yesterday
            if (strcmp(status, "Final") == 0) continue;
    
            const char* datetime = game["datetime"] | "";
            const char* home = game["home_team"]["abbreviation"] | "???";
            const char* away = game["visitor_team"]["abbreviation"] | "???";
    
            nextGameAwayTeam = std::string(away);
            nextGameHomeTeam = std::string(home);
            nextGameStatus   = std::string(status);
            nextGameDateTime = std::string(datetime);
            hasData = true;
            return true;
          }    
        } else {
          Serial.println("No upcoming games found or JSON parse error.");
        }
    
      } else {
        Serial.printf("NBA HTTP Error: %d (%s)\n", httpCode, http.errorToString(httpCode).c_str());
        http.end();
      }
      hasData = false;
      return false;
    }

    std::string getInfo() override {
      if (!hasData) {
        return "Error updating";
      }
      time_t now;
      time(&now);
      time_t tipoff = parseIsoUtc(nextGameDateTime);

      std::string matchup = nextGameAwayTeam + " vs " + nextGameHomeTeam;
      if (tipoff == 0) 
        return "NBA: TBD " + matchup;

      double secondsUntil = difftime(tipoff, now);

      // 1. Live if tip-off time has passed (and status isn't "Final")
      if (secondsUntil <= 0) {
        return "NBA: LIVE " + matchup;
      }
    
      // Convert tip-off to local timezone
      struct tm localTipoff;
      localtime_r(&tipoff, &localTipoff);
      char timeBuf[16];
    
      // 2. Less than 24 hours away -> show HH:MM
      if (secondsUntil < 86400.0) {
        strftime(timeBuf, sizeof(timeBuf), "%H:%M", &localTipoff);
        return "NBA: " + std::string(timeBuf) + " " + matchup;
      }
    
      // 3. More than 24 hours away -> show DD.MM.
      strftime(timeBuf, sizeof(timeBuf), "%d/%m.", &localTipoff);
      return "NBA: " +std::string(timeBuf) + " " + matchup;
    }      
};