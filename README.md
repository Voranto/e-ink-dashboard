# Required Hardware
- esp32-s3-devkitc-1 (8MB RAM)
- Waveshare V2 800x480 e-ink display
- Temperature/Humidity sensor (optional)
- Photosensitive Resistive module (optional)

# Usage
- Create a secrets.h file in /include, with the following definitions: 
```
#pragma once

#define WIFI_SSID 
#define WIFI_PASS 
#define DISPLAY_NAME 

// Weather api
#define WEATHER_API_KEY 
#define LATITUDE 
#define LONGITUDE

// NBA API
#define BALLDONTLIE_API_KEY 

// Trading API
#define FINNHUB_API_KEY 

// Local dufs server, for conf file and todo
#define SERVER_IP 
#define TODO_URL 
// Should be a json file
#define CONF_URL 
#define CALENDAR_ICS 

inline const std::vector<std::string> CALENDAR_ICS_URLS = {
  ,
};
```
- Configure the pin layout to your liking, define in `include/pins.h`
- Compile your own binary using PlatformIO VScode extension. 

# To configure the .conf file
An example format:
```
{
  "borderRadius": 5,
  "refreshMinutes": 30,
  "widgets": [
    { "type": "group", "widgets" : 
    [
      { "type": "name",    "x": 1,   "y": 1,  "w": 200, "h": 40, "text": "Voranto's Dashboard" },
      { "type": "date",    "x": 202, "y": 1,  "w": 130, "h": 40 },
      { "type": "weather", "x": 334, "y": 1,  "w": 90,  "h": 40 },
      { "type": "indoorTemp", "x": 426, "y": 1,  "w": 260,  "h": 40 },
      { "type": "wifi", "x": 688, "y": 1,  "w": 100,  "h": 40 }
    ]
    },
    { "type": "monitor", "x": 1, "y": 42, "w": 250, "h": 300,
      "monitors": [
        { "type": "nba",   "team": "SAS", "id": 27 },
        { "type": "nba",   "team": "PHI" , "id": 23},
        { "type": "nba",   "team": "GSW" , "id": 10},
        { "type": "stock", "ticker": "NVDA" },
        { "type": "stock", "ticker": "MSFT" },
        { "type": "stock", "ticker": "ANT" },
        { "type": "stock", "ticker": "GOOGL" }
      ]
    },
    { "type": "todo",     "x": 253, "y": 42, "w": 250, "h": 300 },
    { "type": "calendar", "x": 505, "y": 42, "w": 250, "h": 300 }
  ]
}
```

# Roadmap
- Add a small web server to fetch capabilities (fonts, etc)
- Per-widget font support in the json conf.
- News widget (Gnews / Hackernews)
- Pages as a widget (with buttons) 
- More monitors (S&P 500)
- Notifications (iNotify / Buzzer)
- Docker container status?
- Nba stats for certain players
- Weather Forecast widget
- Add partial refreshes widgets
- battery investigation
- Ifdef structure for undefined secrets