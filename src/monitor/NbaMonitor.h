#pragma once
#include "BaseMonitor.h"
#include <Fonts/FreeSans9pt7b.h>
#include "secrets.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "utils/timeUtils.h"

// Team names have to be entered as abbreviations (e,g ATL for the Atlanta Hawks)
// Cannot monitor > 5 teams at once
// ID table (from BallDontLie)
/*
abbreviation     id full_name
------------     -- ---------
ATL               1 Atlanta Hawks
BOS               2 Boston Celtics
BKN               3 Brooklyn Nets
CHA               4 Charlotte Hornets
CHI               5 Chicago Bulls
CLE               6 Cleveland Cavaliers
DAL               7 Dallas Mavericks
DEN               8 Denver Nuggets
DET               9 Detroit Pistons
GSW              10 Golden State Warriors
HOU              11 Houston Rockets
IND              12 Indiana Pacers
LAC              13 LA Clippers
LAL              14 Los Angeles Lakers
MEM              15 Memphis Grizzlies
MIA              16 Miami Heat
MIL              17 Milwaukee Bucks
MIN              18 Minnesota Timberwolves
NOP              19 New Orleans Pelicans
NYK              20 New York Knicks
OKC              21 Oklahoma City Thunder
ORL              22 Orlando Magic
PHI              23 Philadelphia 76ers
PHX              24 Phoenix Suns
POR              25 Portland Trail Blazers
SAC              26 Sacramento Kings
SAS              27 San Antonio Spurs
TOR              28 Toronto Raptors
UTA              29 Utah Jazz
WAS              30 Washington Wizards
*/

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
    NbaMonitor(std::string teamName , int teamId,  WiFiClientSecure& sharedClient) : client(sharedClient) {
      this->teamName = teamName;
      this->teamId = teamId;
      client.setCACertBundle(x509_crt_bundle, x509_crt_bundle_len);
    }
    
    bool update() override {
      if (this->teamId <= 0) {
        Serial.println("TeamID has not been defined for this NBA monitor.");
        return false;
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