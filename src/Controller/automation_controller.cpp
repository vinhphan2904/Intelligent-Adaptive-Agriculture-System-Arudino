#include <Arduino.h>
#include <cmath>
#include "automation_controller.h"
#include "../Config/config_threshold.h"
#include "Modules/dayly_light.h"
#include "Modules/time_module.h"
#include "Modules/mqtt.h"

// =====================================================
// PUMP RAIN — dùng soil_percent (đã map 0-100%)
// 0% = khô, 100% = ướt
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

    // Đảo ngưỡng: % thấp = khô → bật, % cao = ướt → tắt
    bool soilDry;
    if (!device.pump_rain) {
        soilDry = sensor.soil_percent <= SOIL_DRY_PERCENT;   // ≤ 50% → bật
    } else {
        soilDry = sensor.soil_percent < SOIL_WET_PERCENT;    // < 80% → giữ bật
    }

    device.pump_rain = soilDry;
}

// =====================================================
// PUMP STORAGE — ẩn, luôn auto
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
// LED — dùng average lux (5h-21h) + hysteresis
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

    // Khung giờ 5-21h
    if (timeInfo.tm_hour < LED_START_HOUR ||
        timeInfo.tm_hour >= LED_STOP_HOUR) {
        device.led = false;
        return;
    }

    // Sensor lỗi → bật LED (an toàn)
    if (!isfinite(sensor.light_lux) || sensor.light_lux < 0) {
        device.led = true;
        return;
    }

    // Lấy lux trung bình trong ngày
    double avgLux = light.getAverageLux();

    if (!isfinite(avgLux) || avgLux < 0) {
        device.led = true;
        return;
    }

    // Hysteresis: 2 ngưỡng
    if (device.led) {
        // Đang bật → tắt khi đủ sáng
        if (avgLux >= LED_AVG_LUX_HIGH) {
            device.led = false;
        }
    } else {
        // Đang tắt → bật khi thiếu sáng
        if (avgLux < LED_AVG_LUX_LOW) {
            device.led = true;
        }
    }
}

// =====================================================
// VENTILATION — window_left + window_right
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
        device.window_left = false;
        device.window_right = false;
        return;
    }

    bool outsideSuitable =
        sensor.temperature_inside > sensor.temperature_outside &&
        sensor.humidity_outside < OUTSIDE_HUMIDITY_LIMIT;

    device.window_left = outsideSuitable;
    device.window_right = outsideSuitable;
}

// =====================================================
// RAIN WINDOW — ẩn, luôn auto
// =====================================================
void controlRainWindow(const SensorData &sensor,DeviceStatus &device) {
    if (!isfinite(sensor.water_percent)) return;

    device.window_rain =
        sensor.raining &&
        sensor.water_percent < WATER_RAIN_MAXIMUM;
}

// =====================================================
// CURTAIN — chỉ dựa vào ánh sáng
// =====================================================
void controlCurtain(
    const SensorData &sensor,
    DeviceStatus &device
) {
    if (device.curtain_status) return;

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
    controlPumpStorage(sensor, device);
    controlPumpRain(sensor, device);
    controlFan(sensor, device);
    controlVentilation(sensor, device);
    controlMist(sensor, device);
    controlLED(sensor, device, light, time);
    controlRainWindow(sensor, device);
    controlCurtain(sensor, device);
}