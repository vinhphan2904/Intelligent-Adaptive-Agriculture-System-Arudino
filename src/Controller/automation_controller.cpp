#include <Arduino.h>
#include <cmath>
#include "automation_controller.h"
#include "../Config/config_threshold.h"
#include "Modules/dayly_light.h"
#include "Modules/time_module.h"
#include "Modules/mqtt.h"

// =====================================================
// PUMP RAIN — web device "pump"
// =====================================================
void controlPumpRain(const SensorData &sensor,DeviceStatus &device){
    // Tắt nguồn → tắt bơm ngay
    if (!isDevicePowered("pump")) {
        device.pump_rain = false;
        return;
    }

    // Có override → dùng override
    if (hasManualOverride("pump")) {
        device.pump_rain = getManualOverride("pump");
        return;
    }

    // Auto
    if (!isfinite(sensor.soil_average)) return;

    // Bảo vệ bồn nước
    if (!isfinite(sensor.water_percent) ||
        sensor.water_percent <= WATER_STORAGE_START) {
        device.pump_rain = false;
        return;
    }

    bool soilDry;
    if (!device.pump_rain) {
        soilDry = sensor.soil_average >= SOIL_DRY_THRESHOLD;
    } else {
        soilDry = sensor.soil_average > SOIL_WET_THRESHOLD;
    }

    device.pump_rain = soilDry;
}

// =====================================================
// PUMP STORAGE — ẩn, luôn auto, không điều khiển từ web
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
        device.fan = false;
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
        device.mist = false;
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
// LED
// =====================================================
void controlLED(const SensorData &sensor,DeviceStatus &device,DAILY_LIGHT &light,TIMEMODULE &time) {
    if (!isDevicePowered("led")) {
        device.led = false;
        return;
    }

    if (hasManualOverride("led")) {
        device.led = getManualOverride("led");
        return;
    }

    if (
        !isfinite(sensor.light_lux) ||
        sensor.light_lux < 0
    ) {
        return;
    }

    tm timeInfo;
    if (!time.getTime(timeInfo)) {
        return;
    }

    // Đèn hoạt động trong [LED_START_HOUR, LED_STOP_HOUR)
    if (timeInfo.tm_hour < LED_START_HOUR ||
        timeInfo.tm_hour >= LED_STOP_HOUR) {
        device.led = false;
        return;
    }

    double dailyLuxHours = light.getDailyLuxHours();

    device.led =
        dailyLuxHours < DAILY_LIGHT_TARGET_LUX_HOURS;
}

// =====================================================
// VENTILATION — window_left + window_right
// Tắt nguồn → GIỮ NGUYÊN trạng thái, KHÔNG reset về đóng
// (servo đang chạy dở thì chạy hết hành trình rồi dừng)
// =====================================================
void controlVentilation(const SensorData &sensor,DeviceStatus &device) {
    if (!isDevicePowered("window")) {
        // Giữ nguyên window_left / window_right
        // → applyOutputs sẽ không gọi open/close
        // → servo đang chạy thì tiếp tục monitor đến hết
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
// RAIN WINDOW — không có trên web, luôn auto
// =====================================================
void controlRainWindow(const SensorData &sensor,DeviceStatus &device) {
    if (!isfinite(sensor.water_percent)) return;

    device.window_rain =
        sensor.raining &&
        sensor.water_percent < WATER_RAIN_MAXIMUM;
}

// =====================================================
// CURTAIN — không có trên web, luôn auto
// =====================================================
void controlCurtain(
    const SensorData &sensor,
    DeviceStatus &device
) {
    if (device.curtain_status) return;

    if (!isfinite(sensor.light_lux) ||
        !isfinite(sensor.temperature_outside)) {
        return;
    }

    bool shouldClose =
        sensor.light_lux >= CURTAIN_LIGHT_CLOSE &&
        sensor.temperature_outside >= CURTAIN_TEMP_CLOSE;

    bool shouldOpen =
        sensor.light_lux <= CURTAIN_LIGHT_OPEN &&
        sensor.temperature_outside <= CURTAIN_TEMP_OPEN;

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
    controlPumpStorage(sensor, device);   // ẩn, luôn auto
    controlPumpRain(sensor, device);      // web điều khiển được
    controlFan(sensor, device);
    controlVentilation(sensor, device);
    controlMist(sensor, device);
    controlLED(sensor, device, light, time);
    controlRainWindow(sensor, device);    // ẩn, luôn auto
    controlCurtain(sensor, device);       // ẩn, luôn auto
}