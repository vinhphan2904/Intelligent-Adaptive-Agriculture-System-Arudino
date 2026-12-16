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

    if (!isfinite(currentLux) || currentLux < 0) {
        return;
    }

    // Lấy thời gian từ TIMEMODULE
    tm timeInfo;

    if (!this->timeModule->getTime(timeInfo)) {
        return;
    }

    // Kiểm tra ngày mới
    if (
        lastDay != timeInfo.tm_yday ||
        lastYear != timeInfo.tm_year
    ) {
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

    unsigned long elapsed =
        currentMillis - lastLightUpdate;

    lastLightUpdate = currentMillis;

    if (elapsed > 5000) {
        previousLux = currentLux;
        return;
    }

    double elapsedSeconds = elapsed / 1000.0;

    // Tích phân hình thang
    double averageLux =
        (previousLux + currentLux) / 2.0;

    dailyLuxSeconds += averageLux * elapsedSeconds;

    previousLux = currentLux;
}

double DAILY_LIGHT::getDailyLuxHours() const {
    return dailyLuxSeconds / 3600.0;
}