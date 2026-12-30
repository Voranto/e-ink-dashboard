#pragma once
#include <time.h>
#include <string>
#include <cstdio>
#include <cstring>

static inline int64_t daysFromCivil(int y, unsigned m, unsigned d) {
  y -= m <= 2;
  const int era = (y >= 0 ? y : y - 399) / 400;
  const unsigned yoe = (unsigned)(y - era * 400);
  const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return (int64_t)era * 146097 + (int64_t)doe - 719468;
}

static inline time_t utcToEpoch(int year, int month, int day, int hour, int min, int sec) {
  return (time_t)(daysFromCivil(year, (unsigned)month, (unsigned)day) * 86400
                  + hour * 3600 + min * 60 + sec);
}

// Helper: Parses ISO-8601 UTC string ("2025-01-05T23:00:00.000Z") into epoch seconds
inline time_t parseIsoUtc(const std::string& iso) {
  int y, mo, d, hh, mm, ss;
  if (sscanf(iso.c_str(), "%d-%d-%dT%d:%d:%d", &y, &mo, &d, &hh, &mm, &ss) != 6) {
    return 0;
  }
  return utcToEpoch(y, mo, d, hh, mm, ss);
}


time_t getToday() {
  time_t now;
  return time(&now);
}

inline time_t parseIcsDateTime(const std::string& val, bool& isAllDay) {
  struct tm t = {0};
  isAllDay = false;

  if (val.length() == 8) {
    if (sscanf(val.c_str(), "%4d%2d%2d", &t.tm_year, &t.tm_mon, &t.tm_mday) != 3) return 0;
    t.tm_year -= 1900;
    t.tm_mon -= 1;
    t.tm_isdst = -1;
    isAllDay = true;
    return mktime(&t);                 // local midnight
  }

  if (val.length() >= 15) {
    int y, mo, d, hh, mm, ss;
    if (sscanf(val.c_str(), "%4d%2d%2dT%2d%2d%2d", &y, &mo, &d, &hh, &mm, &ss) != 6) {
      return 0;
    }
    if (val.back() == 'Z') {
      return utcToEpoch(y, mo, d, hh, mm, ss);   // UTC, no TZ juggling
    }
    t.tm_year = y - 1900;
    t.tm_mon = mo - 1;
    t.tm_mday = d;
    t.tm_hour = hh;
    t.tm_min = mm;
    t.tm_sec = ss;
    t.tm_isdst = -1;
    return mktime(&t);                 // floating local time
  }
  return 0;
}