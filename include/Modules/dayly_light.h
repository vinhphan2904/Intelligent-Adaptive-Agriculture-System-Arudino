#ifndef DAILY_LIGHT_H
#define DAILY_LIGHT_H

#include <Arduino.h>
#include <time.h>
#include <cmath>
#include "Modules/time_module.h"

class DAILY_LIGHT {
private:
    TIMEMODULE* timeModule;
    double dailyLuxSeconds = 0.0;
    double previousLux = 0.0;
    unsigned long lastLightUpdate = 0;
    int lastDay = -1;
    int lastYear = -1;
    bool hasPreviousLux = false;

public:
    DAILY_LIGHT(TIMEMODULE* timeModule);
    void update(double currentLux);
    double getDailyLuxHours() const;
    double getAverageLux() const;   // lux trung bình mỗi giây trong 5-21h
    void reset();
};

#endif