#pragma once
#include <time.h>
#include <string>
#include <cstdio>
#include <cstring>

// Helper: Parses ISO-8601 UTC string ("2025-01-05T23:00:00.000Z") into epoch seconds
time_t parseIsoUtc(const std::string& iso) {
  struct tm tmUtc = {0};
  if (sscanf(iso.c_str(), "%d-%d-%dT%d:%d:%d",
             &tmUtc.tm_year, &tmUtc.tm_mon, &tmUtc.tm_mday,
             &tmUtc.tm_hour, &tmUtc.tm_min, &tmUtc.tm_sec) != 6) {
    return 0;
  }
  tmUtc.tm_year -= 1900;
  tmUtc.tm_mon -= 1;

  // Save current TZ, parse as UTC, then restore local TZ
  const char* oldTz = getenv("TZ");
  std::string savedTz = oldTz ? oldTz : "";

  setenv("TZ", "UTC0", 1);
  tzset();
  time_t epoch = mktime(&tmUtc);

  if (!savedTz.empty()) {
    setenv("TZ", savedTz.c_str(), 1);
  } else {
    unsetenv("TZ");
  }
  tzset();

  return epoch;
}

time_t getToday() {
  time_t now;
  return time(&now);
}

time_t parseIcsDateTime(const std::string& val, bool& isAllDay) {
  struct tm t = {0};
  isAllDay = false;

  if (val.length() == 8) {
    if (sscanf(val.c_str(), "%4d%2d%2d", &t.tm_year, &t.tm_mon, &t.tm_mday) != 3) return 0;
    t.tm_year -= 1900;
    t.tm_mon -= 1;
    t.tm_isdst = -1;
    isAllDay = true;
    return mktime(&t); 
  }

  if (val.length() >= 15) {
    if (sscanf(val.c_str(), "%4d%2d%2dT%2d%2d%2d",
               &t.tm_year, &t.tm_mon, &t.tm_mday,
               &t.tm_hour, &t.tm_min, &t.tm_sec) != 6) {
      return 0;
    }
    t.tm_year -= 1900;
    t.tm_mon -= 1;

    if (val.back() == 'Z') {
      const char* oldTz = getenv("TZ");
      std::string savedTz = oldTz ? oldTz : "";

      setenv("TZ", "UTC0", 1);
      tzset();
      time_t epoch = mktime(&t);

      if (!savedTz.empty()) setenv("TZ", savedTz.c_str(), 1);
      else unsetenv("TZ");
      tzset();

      return epoch;
    } else {
      t.tm_isdst = -1;
      return mktime(&t);
    }
  }
  return 0;
}
