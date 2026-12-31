#pragma once
#include "BaseWidget.h"
#include <Fonts/FreeSans9pt7b.h>
#include "secrets.h"
#include <vector>

class WidgetGroup : public BaseWidget {
  private:
    std::vector<BaseWidget*> widgets;
    
    void updateDimensions(BaseWidget& w) {
      std::pair<int16_t,int16_t> origin = w.getOrigin();
      std::pair<int16_t,int16_t> dimensions = w.getDimensions();

      int16_t oldOriginX = this->topLeftCornerX;
      int16_t oldOriginY = this->topLeftCornerY;

      int16_t rightEdge = (int16_t)(origin.first + dimensions.first);
      int16_t bottomEdge = (int16_t)(origin.second + dimensions.second);

      this->topLeftCornerX = std::min(this->topLeftCornerX, origin.first);
      this->topLeftCornerY = std::min(this->topLeftCornerY, origin.second);

      this->width = std::max((int16_t)(oldOriginX + this->width - this->topLeftCornerX),
                             (int16_t)(rightEdge - this->topLeftCornerX));
      this->height = std::max((int16_t)(oldOriginY + this->height - this->topLeftCornerY),
                              (int16_t)(bottomEdge - this->topLeftCornerY));
    }


  public:
    WidgetGroup(int16_t borderRadius, U8G2_FOR_ADAFRUIT_GFX& u8g2Ref, const std::vector<BaseWidget*>& widgets)
      : BaseWidget(0, 0, 0, 0, borderRadius, u8g2Ref, defaultUpdateInterval, "", "") {
        for (BaseWidget* w : widgets) {
          this->addWidget(w);
        }
      }
    
    

    void addWidget(BaseWidget* w) {
      if (!w) return;
      w->setBorderless();
      this->updateDimensions(*w);
      widgets.emplace_back(w);
    }

    bool fetchData() override {
      bool ans = false;
      for (BaseWidget* w : widgets) {
        ans |= w->fetchData();
      }
      return ans;
    }

    void draw(Adafruit_GFX& gfx) override {
      drawCardFrame(gfx);
      for (BaseWidget* w : widgets) {
        w->draw(gfx);
      }
    }
};