#pragma once
#include <tuple>
#include <GxEPD2_BW.h>
#include <string>

class BaseMonitor {
  public:
    virtual bool update() = 0;
    virtual std::string getInfo();
};