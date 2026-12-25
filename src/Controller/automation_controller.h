#ifndef AUTOMATION_CONTROLLER_H
#define AUTOMATION_CONTROLLER_H

#include "../Data/sensor_data.h"
#include "../Data/device_status.h"
#include "Modules/dayly_light.h"
#include "Modules/time_module.h"

void automationController(
    const SensorData &sensor,
    DeviceStatus &device,
    DAILY_LIGHT &light,
    TIMEMODULE &time
);

// Curtain manual override (từ terminal)
void setCurtainManualOverride(bool value);
void clearCurtainManualOverride();
bool hasCurtainManualOverride();

#endif