#include <Arduino.h>
#include <cmath>
#include "automation_controller.h"
#include "../Config/config_threshold.h"
#include "Modules/dayly_light.h"
#include "Modules/time_module.h"
#include "Modules/mqtt.h"

// =====================================================
// CURTAIN MANUAL OVERRIDE (từ terminal)
// =====================================================
static bool curtain_manual_override = false;
static bool curtain_manual_value = false;

void setCurtainManualOverride(bool value) {
    curtain_manual_override = true;
    curtain_manual_value = value;
}

void clearCurtainManualOverride() {
    curtain_manual_override = false;
}

bool hasCurtainManualOverride() {
    return curtain_manual_override;
}

// =====================================================
// PUMP RAIN
// =====================================================
void controlPumpRain(const SensorData &sensor,DeviceStatus &device){
    if (!isDevicePowered("pump")) {
        return;
    }

    if (hasManualOverride("pump")) {
        device.pump_rain = getManualOverride("pump");
        return;
    }

    if (!isfinite(sensor.soil_percent)) return;

    if (!isfinite(sensor.water_percent) ||
        sensor.water_percent <= WATER_STORAGE_START) {
        device.pump_rain = false;
        return;
    }

    bool soilDry;
    if (!device.pump_rain) {
        soilDry = sensor.soil_percent <= SOIL_DRY_PERCENT;
    } else {
        soilDry = sensor.soil_percent < SOIL_WET_PERCENT;
    }

    device.pump_rain = soilDry;
}

// =====================================================
// PUMP STORAGE
// =====================================================
void controlPumpStorage(const SensorData &sensor,DeviceStatus &device) {
    if (!isfinite(sensor.water_percent)) return;

    if (sensor.water_percent <= WATER_STORAGE_START) {
        device.pump_storage = true;
    }
    else if (sensor.water_percent >= WATER_STORAGE_STOP) {
        device.pump_storage = false;
    }
}

// =====================================================
// FAN
// =====================================================
void controlFan(const SensorData &sensor, DeviceStatus &device) {
    if (!isDevicePowered("fan")) {
        return;
    }

    if (hasManualOverride("fan")) {
        device.fan = getManualOverride("fan");
        return;
    }

    if (
        !isfinite(sensor.temperature_inside) ||
        !isfinite(sensor.humidity_inside)
    ) {
        return;
    }

    if (
        sensor.temperature_inside >= FAN_TEMP_ON ||
        sensor.humidity_inside >= FAN_HUMIDITY_ON
    ) {
        device.fan = true;
    }
    else if (
        sensor.temperature_inside <= FAN_TEMP_OFF &&
        sensor.humidity_inside <= FAN_HUMIDITY_OFF
    ) {
        device.fan = false;
    }
}

// =====================================================
// MIST
// =====================================================
void controlMist(const SensorData &sensor,DeviceStatus &device) {
    if (!isDevicePowered("misting")) {
        return;
    }

    if (hasManualOverride("misting")) {
        device.mist = getManualOverride("misting");
        return;
    }

    if (!isfinite(sensor.humidity_inside)) return;

    if (device.window_left || device.window_right) {
        device.mist = false;
        return;
    }

    if (sensor.humidity_inside <= MIST_HUMIDITY_ON) {
        device.mist = true;
    }
    else if (sensor.humidity_inside >= MIST_HUMIDITY_OFF) {
        device.mist = false;
    }
}

// =====================================================
// LED — dùng lux tức thời so với target
// =====================================================
void controlLED(const SensorData &sensor,DeviceStatus &device,DAILY_LIGHT &light,TIMEMODULE &time) {
    if (!isDevicePowered("led")) {
        return;
    }

    if (hasManualOverride("led")) {
        device.led = getManualOverride("led");
        return;
    }

    tm timeInfo;
    if (!time.getTime(timeInfo)) {
        return;
    }

    if (timeInfo.tm_hour < LED_START_HOUR ||
        timeInfo.tm_hour >= LED_STOP_HOUR) {
        device.led = false;
        return;
    }

    if (!isfinite(sensor.light_lux) || sensor.light_lux < 0) {
        return;
    }

    double targetLux = DAILY_LIGHT_TARGET_LUX_HOURS / (LED_STOP_HOUR - LED_START_HOUR);

    if (sensor.light_lux < targetLux) {
        device.led = true;
    } else {
        device.led = false;
    }
}

// =====================================================
// VENTILATION
// =====================================================
void controlVentilation(const SensorData &sensor,DeviceStatus &device) {
    if (!isDevicePowered("window")) {
        return;
    }

    if (hasManualOverride("window")) {
        bool status = getManualOverride("window");
        device.window_left = status;
        device.window_right = status;
        return;
    }

    if (sensor.raining) {
        device.window_left = false;
        device.window_right = false;
        return;
    }

    if (
        !isfinite(sensor.temperature_inside) ||
        !isfinite(sensor.temperature_outside) ||
        !isfinite(sensor.humidity_inside) ||
        !isfinite(sensor.humidity_outside)
    ) {
        return;
    }

    bool outsideSuitable =
        sensor.temperature_inside > sensor.temperature_outside &&
        sensor.humidity_outside < OUTSIDE_HUMIDITY_LIMIT;

    device.window_left = outsideSuitable;
    device.window_right = outsideSuitable;
}

// =====================================================
// RAIN WINDOW
// =====================================================
void controlRainWindow(const SensorData &sensor,DeviceStatus &device) {
    if (!isfinite(sensor.water_percent)) return;

    device.window_rain =
        sensor.raining &&
        sensor.water_percent < WATER_RAIN_MAXIMUM;
}

// =====================================================
// CURTAIN — có manual override từ terminal
// =====================================================
void controlCurtain(
    const SensorData &sensor,
    DeviceStatus &device
) {
    if (device.curtain_status) return;

    // Manual override từ terminal → block auto
    if (curtain_manual_override) {
        if (device.curtain_target != curtain_manual_value) {
            device.curtain_target = curtain_manual_value;
            device.curtain_status = true;
        }
        return;
    }

    if (!isfinite(sensor.light_lux) || sensor.light_lux < 0) {
        return;
    }

    bool shouldClose = sensor.light_lux >= CURTAIN_LIGHT_CLOSE;
    bool shouldOpen  = sensor.light_lux <= CURTAIN_LIGHT_OPEN;

    if (!device.curtain_target && shouldClose) {
        device.curtain_target = true;
        device.curtain_status = true;
    }
    else if (device.curtain_target && shouldOpen) {
        device.curtain_target = false;
        device.curtain_status = true;
    }
}

// =====================================================
// MAIN
// =====================================================
void automationController(
    const SensorData &sensor,
    DeviceStatus &device,
    DAILY_LIGHT &light,
    TIMEMODULE &time
) {
    if (millis() < BOOT_DELAY_MS) {
        return;
    }

    controlPumpStorage(sensor, device);
    controlPumpRain(sensor, device);
    controlFan(sensor, device);
    controlVentilation(sensor, device);
    controlMist(sensor, device);
    controlLED(sensor, device, light, time);
    controlRainWindow(sensor, device);
    controlCurtain(sensor, device);
}