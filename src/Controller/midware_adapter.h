#ifndef MIDWARE_ADAPTER_H
#define MIDWARE_ADAPTER_H

#include "../Data/sensor_data.h"
#include "../Data/device_status.h"
#include "Modules/dayly_light.h"
#include "Modules/time_module.h"
#include <Arduino.h>
// Khởi tạo toàn bộ module phần cứng
void initHardware(TIMEMODULE &time,DAILY_LIGHT &light);

// Đọc cảm biến và cập nhật dữ liệu mới nhất
void readSensors(SensorData &sensor);

// Áp dụng trạng thái thiết bị xuống phần cứng
void applyOutputs(DeviceStatus &status);

// Xử lý MQTT
void mqttLoop();
void mqtt_publish(String topic,const SensorData& sensor);

void reconnectModule();
#endif