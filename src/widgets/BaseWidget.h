#pragma once
#include <tuple>
#include <GxEPD2_BW.h>
#include <WiFiClientSecure.h>
#include <WiFiClient.h>

unsigned long defaultUpdateInterval = 1000UL * 60 * 30;

class BaseWidget {
  protected:
    int16_t topLeftCornerX;
    int16_t topLeftCornerY;
    int16_t height;
    int16_t width;
    int16_t borderRadius;
    bool drawBorder = true;

    bool dirty = true;

    unsigned long updateIntervalMs;
    unsigned long lastUpdateMs = 0;

    void drawCenteredText(Adafruit_GFX& gfx, const char* text, int16_t baselineY) {
      int16_t x1, y1;
      uint16_t tw, th;
      gfx.getTextBounds(text, 0, baselineY, &x1, &y1, &tw, &th);
      gfx.setCursor(topLeftCornerX + (width - tw) / 2, baselineY);
      gfx.print(text);
    }

    void drawOffsetText(Adafruit_GFX& gfx, const char* text, int16_t baselineY, int16_t offsetX) {
      int16_t x1, y1;
      uint16_t tw, th;
      gfx.getTextBounds(text, 0, baselineY, &x1, &y1, &tw, &th);
      gfx.setCursor(topLeftCornerX + (width - tw) / 2 + offsetX, baselineY);
      gfx.print(text);
    }

    void drawCardFrame(Adafruit_GFX& gfx) {
      if (!drawBorder) return;
      gfx.drawRoundRect(topLeftCornerX, topLeftCornerY, width, height, this->borderRadius, 0x0000);
    }
  public:
    // borderRadius = -1 to not draw border
    BaseWidget(int16_t topLeftCornerX, int16_t topLeftCornerY, int16_t width, int16_t height, int16_t borderRadius = 0, unsigned long updateIntervalMs = 30000) {
      this->topLeftCornerX = topLeftCornerX;
      this->topLeftCornerY = topLeftCornerY;
      this->width = width;
      this->height = height;
      if (borderRadius == -1) {
        this->drawBorder = false;
      }
      this->borderRadius = borderRadius;
      this->updateIntervalMs = updateIntervalMs;
    }
  
    std::tuple<int16_t,int16_t> getOrigin() {
      return std::make_tuple(topLeftCornerX, topLeftCornerY);
    }

    std::tuple<int16_t,int16_t> getDimensions() {
      return std::make_tuple(width, height);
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