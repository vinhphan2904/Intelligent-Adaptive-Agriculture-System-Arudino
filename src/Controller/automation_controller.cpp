#include <Arduino.h>
#include <cmath>
#include "automation_controller.h"
#include "../Config/config_threshold.h"
#include "Modules/dayly_light.h"
#include "Modules/time_module.h"
#include "Modules/mqtt.h"

// =====================================================
// PUMP RAIN
// =====================================================
void controlPumpRain(const SensorData &sensor,DeviceStatus &device){
    // Nếu device đang unlock + có override → dùng override
    if (isDeviceUnlocked("pump") && hasManualOverride("pump")) {
        device.pump_rain = getManualOverride("pump");
        return;
    }

    // Nếu locked → giữ nguyên trạng thái hiện tại, không cập nhật
    // (nhưng vẫn chạy auto bình thường — vì locked = không cho điều khiển tay,
    //  không phải tắt auto. Comment của bạn: "khoá nghĩa là không hoạt động
    //  thì khi gặp thì cứ return" → hiểu là: nếu locked thì không cho override,
    //  auto vẫn chạy.)
    // → Ở đây ta chạy auto bình thường.

    if (!isfinite(sensor.soil_average)) return;

    // Bảo vệ bồn nước: không cho bơm khi bồn gần cạn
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
// PUMP STORAGE
// =====================================================
void controlPumpStorage(const SensorData &sensor,DeviceStatus &device) {
    if (isDeviceUnlocked("pump") && hasManualOverride("pump")) {
        device.pump_storage = getManualOverride("pump");
        return;
    }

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
void controlFan(const