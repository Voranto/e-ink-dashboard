#pragma once
#include <tuple>
#include <GxEPD2_BW.h>
#include <WiFiClientSecure.h>
#include <WiFiClient.h>
#include <U8g2_for_Adafruit_GFX.h>
#include "fonts.h"
#include "utils/fontTable.h"
unsigned long defaultUpdateInterval;

struct HttpGuard {
  HTTPClient& http;
  WiFiClientSecure& client;
  ~HttpGuard() { http.end(); client.stop(); }
};


class BaseWidget {
  protected:
    int16_t topLeftCornerX;
    int16_t topLeftCornerY;
    int16_t height;
    int16_t width;
    int16_t borderRadius;
    char titleFont[32] = {0};
    char contentFont[32] = {0};
    
    bool drawBorder = true;

    U8G2_FOR_ADAFRUIT_GFX& u8g2;

    bool dirty = true;

    unsigned long updateIntervalMs;
    unsigned long lastUpdateMs = 0;

    void drawCenteredText(const char* text, int16_t baselineY) {
      int16_t tw = u8g2.getUTF8Width(text);
      u8g2.setCursor(topLeftCornerX + (width - tw) / 2, baselineY);
      u8g2.print(text);
    }

    void drawOffsetText(const char* text, int16_t baselineY, int16_t offsetX) {
      int16_t tw = u8g2.getUTF8Width(text);
      u8g2.setCursor(topLeftCornerX + (width - tw) / 2 + offsetX, baselineY);
      u8g2.print(text);
    }

    void drawCardFrame(Adafruit_GFX& gfx) {
      if (!drawBorder) return;
      gfx.drawRoundRect(topLeftCornerX, topLeftCornerY, width, height, this->borderRadius, 0x0000);
    }
  public:
    // borderRadius = -1 to not draw border
    BaseWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius ,U8G2_FOR_ADAFRUIT_GFX& u8g2Ref, unsigned long updateIntervalMs, const char* titleFontIn, const char* contentFontIn) : u8g2(u8g2Ref){
      this->topLeftCornerX = topLeftCornerX;
      this->topLeftCornerY = topLeftCornerY;
      this->width = width;
      this->height = height;
      if (borderRadius == -1) {
        this->drawBorder = false;
      }
      this->borderRadius = borderRadius;
      this->updateIntervalMs = updateIntervalMs;
      strlcpy(this->titleFont, titleFontIn ? titleFontIn : "", sizeof(this->titleFont));
      strlcpy(this->contentFont, contentFontIn ? contentFontIn : "", sizeof(this->contentFont));
    }
  
    std::pair<int16_t,int16_t> getOrigin() {
      return std::make_pair(topLeftCornerX, topLeftCornerY);
    }

    std::pair<int16_t,int16_t> getDimensions() {
      return std::make_pair(width, height);
    }

    void setBorderless() {
      this->drawBorder = false;
    }

    bool tick(unsigned long nowMs, bool force = false) {
      if (force || lastUpdateMs == 0 || (nowMs - lastUpdateMs >= updateIntervalMs)) {
        lastUpdateMs = nowMs;
        if (fetchData()) {
          dirty = true;
        }
      }
      return dirty;
    }

    bool isDirty() const { return dirty; }
    void clearDirty() { dirty = false; }

    virtual bool fetchData() = 0;
    virtual void draw(Adafruit_GFX& gfx) = 0;
};