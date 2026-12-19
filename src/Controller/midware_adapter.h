#ifndef MIDWARE_ADAPTER_H
#define MIDWARE_ADAPTER_H

#include "../Data/sensor_data.h"
#include "../Data/device_status.h"
#include "Modules/dayly_light.h"
#include "Modules/time_module.h"
#include <Arduino.h>

void initHardware(TIMEMODULE &time,DAILY_LIGHT &light);

void readSensors(SensorData &sensor);

void applyOutputs(DeviceStatus &status);

void mqttLoop();
void mqtt_publish(String topic,const SensorData& sensor,const DeviceStatus& device);   // ← ĐỔI SIGNATURE

void reconnectModule();
#endif