#include "Modules/dayly_light.h"

DAILY_LIGHT::DAILY_LIGHT(TIMEMODULE* timeModule) {
    this->timeModule = timeModule;
}

void DAILY_LIGHT::reset() {
    dailyLuxSeconds = 0.0;
    previousLux = 0.0;
    lastLightUpdate = millis();
    hasPreviousLux = false;
}

void DAILY_LIGHT::update(double currentLux) {
    if (!isfinite(currentLux) || currentLux < 0) return;

    tm timeInfo;
    if (!this->timeModule->getTime(timeInfo)) return;

    if (lastDay != timeInfo.tm_yday || lastYear != timeInfo.tm_year) {
        dailyLuxSeconds = 0.0;
        lastDay = timeInfo.tm_yday;
        lastYear = timeInfo.tm_year;
        previousLux = 0.0;
        lastLightUpdate = millis();
        hasPreviousLux = false;
        return;
    }

    unsigned long currentMillis = millis();
    if (!hasPreviousLux) {
        previousLux = currentLux;
        lastLightUpdate = currentMillis;
        hasPreviousLux = true;
        return;
    }

    unsigned long elapsed = currentMillis - lastLightUpdate;
    lastLightUpdate = currentMillis;

    if (elapsed > 5000) {
        previousLux = currentLux;
        return;
    }

    double elapsedSeconds = elapsed / 1000.0;
    double averageLux = (previousLux + currentLux) / 2.0;
    dailyLuxSeconds += averageLux * elapsedSeconds;
    previousLux = currentLux;
}

double DAILY_LIGHT::getDailyLuxHours() const {
    return dailyLuxSeconds / 3600.0;
}

// Lux trung bình mỗi giây trong khung 5h-21h
double DAILY_LIGHT::getAverageLux() const {
    if (dailyLuxSeconds <= 0) return 0.0;

    tm timeInfo;
    if (!this->timeModule->getTime(timeInfo)) return 0.0;

    int currentSec = timeInfo.tm_hour * 3600 + timeInfo.tm_min * 60 + timeInfo.tm_sec;
    int startSec = 5 * 3600;      // 5:00
    int endSec = 21 * 3600;       // 21:00

    int elapsedInWindow = currentSec - startSec;
    if (elapsedInWindow <= 0) return 0.0;
    if (elapsedInWindow > (endSec - startSec)) {
        elapsedInWindow = endSec - startSec;
    }

    return dailyLuxSeconds / elapsedInWindow;
}