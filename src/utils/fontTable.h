// fontTable.h
#pragma once
#include <U8g2_for_Adafruit_GFX.h>
#include <string.h>

struct FontEntry { const char* name; const uint8_t* font; };

const FontEntry fontTable[] = {
  // Small body text
  {"6x13",       u8g2_font_6x13_tf},
  {"helvR10",    u8g2_font_helvR10_tf},
  {"profont12",  u8g2_font_profont12_tf},

  // Normal / medium
  {"helvB10",    u8g2_font_helvB10_tf},
  {"helvB12",    u8g2_font_helvB12_tf},
  {"fub14",      u8g2_font_fub14_tf},

  // Titles / large
  {"helvB18",    u8g2_font_helvB18_tf},
  {"fub20",      u8g2_font_fub20_tf},
  {"logisoso24", u8g2_font_logisoso24_tf},
};

inline const uint8_t* findFont(const char* name, const uint8_t* fallback) {
  if (!name) return fallback;
  for (const FontEntry& f : fontTable)
    if (!strcmp(f.name, name)) return f.font;
  return fallback;
}