#include <Arduino.h>
#include "automation_controller.h"
#include "../Config/config_threshold.h"
#include "Modules/dayly_light.h"
#include "Modules/time_module.h"

// =====================================================
// PUMP RAIN - BƠM TƯỚI
// Dùng chân D0 của ESP8266
// =====================================================


void controlPumpRain(const SensorData &sensor,DeviceStatus &device){
    bool soilDry;

    if (!device.pump_rain) {
        soilDry = sensor.soil_average >= SOIL_DRY_THRESHOLD;
    } else {
        soilDry = sensor.soil_average > SOIL_WET_THRESHOLD;
    }

    // Bảo vệ bơm khi bồn gần cạn

    device.pump_rain = soilDry;
}


// =====================================================
// PUMP STORAGE - BƠM CẤP NƯỚC VÀO BỒN
// Dùng PCF8574_2 P3
// =====================================================

void controlPumpStorage(const SensorData &sensor,DeviceStatus &device) {
    if (sensor.water_percent <= WATER_STORAGE_START) {
        device.pump_storage = true;
    }
    else if (sensor.water_percent >= WATER_STORAGE_STOP) {
        device.pump_storage = false;
    }
}


// =====================================================
// FAN - QUẠT
// =====================================================


void controlFan(const SensorData &sensor, DeviceStatus &device) {
    if (
        !isfinite(sensor.temperature_inside) ||
        !isfinite(sensor.humidity_inside)
    ) {
        return;
    }

    // Bật quạt khi nhiệt độ hoặc độ ẩm cao
    if (
        sensor.temperature_inside >= FAN_TEMP_ON ||
        sensor.humidity_inside >= FAN_HUMIDITY_ON
    ) {
        device.fan = true;
    }

    // Chỉ tắt khi cả nhiệt độ và độ ẩm đều xuống thấp
    else if (
        sensor.temperature_inside <= FAN_TEMP_OFF &&
        sensor.humidity_inside <= FAN_HUMIDITY_OFF
    ) {
        device.fan = false;
    }
}

// =====================================================
// MIST - PHUN SƯƠNG
// =====================================================

void controlMist(const SensorData &sensor,DeviceStatus &device) {
    if (!isfinite(sensor.humidity_inside)) {
        return;
    }

    // Khi thông gió đang mở, ưu tiên sử dụng
    // không khí ngoài trời thay vì phun sương.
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
// LED - ĐÈN
// =====================================================

void controlLED(const SensorData &sensor,DeviceStatus &device,DAILY_LIGHT &light,TIMEMODULE &time) {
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

    if (timeInfo.tm_hour >= LED_STOP_HOUR || timeInfo.tm_hour <= LED_START_HOUR) {
        device.led = false;
        return;
    }

    double dailyLuxHours =
        light.getDailyLuxHours();

    device.led =
        dailyLuxHours < DAILY_LIGHT_TARGET_LUX_HOURS;
}


// =====================================================
// VENTILATION - CỬA THÔNG GIÓ
// =====================================================

void controlVentilation(const SensorData &sensor,DeviceStatus &device) {
    // Trời mưa: đóng cửa thông gió
    if (sensor.raining) {
        device.window_left = false;
        device.window_right = false;
        return;
    }

    // Dữ liệu cảm biến không hợp lệ: đóng cửa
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

    // Điều kiện thông gió
    bool outsideSuitable =
        sensor.temperature_inside > sensor.temperature_outside &&
        sensor.humidity_outside < OUTSIDE_HUMIDITY_LIMIT;

    device.window_left = outsideSuitable;
    device.window_right = outsideSuitable;
}

// =====================================================
// RAIN WINDOW - CỬA THU NƯỚC MƯA
// =====================================================


void controlRainWindow(const SensorData &sensor,DeviceStatus &device) {
    device.window_rain =
        sensor.raining &&
        sensor.water_percent < WATER_RAIN_MAXIMUM;
}
// =====================================================
// CURTAIN - RÈM CHE NẮNG
// =====================================================

void controlCurtain(
    const SensorData &sensor,
    DeviceStatus &device
) {
    // Motor đang chạy thì chờ chạy hết hành trình
    if (device.curtain_status) {
        return;
    }

    // Điều kiện kéo rèm:
    // Ánh sáng mạnh VÀ nhiệt độ ngoài trời cao
    bool shouldClose =
        sensor.light_lux >= CURTAIN_LIGHT_CLOSE &&
        sensor.temperature_outside >= CURTAIN_TEMP_CLOSE;

    // Điều kiện thả rèm:
    // Ánh sáng yếu VÀ nhiệt độ ngoài trời đã giảm
    bool shouldOpen =
        sensor.light_lux <= CURTAIN_LIGHT_OPEN &&
        sensor.temperature_outside <= CURTAIN_TEMP_OPEN;

    // Kéo rèm
    if (!device.curtain_target && shouldClose) {
        device.curtain_target = true;
        device.curtain_status = true;
    }

    // Thả rèm
    else if (device.curtain_target && shouldOpen) {
        device.curtain_target = false;
        device.curtain_status = true;
    }
}
// =====================================================
// MAIN AUTOMATION CONTROLLER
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