#include "Controller/midware_adapter.h"
#include "Data/sensor_data.h"
#include "Data/device_status.h"
#include "Config/config_threshold.h"
#include "Controller/automation_controller.h"
#include <vector>
#include "Modules/time_module.h"
#include "Modules/dayly_light.h"

SensorData sensor;
DeviceStatus device;
TIMEMODULE timeInfo;
DAILY_LIGHT lightInfo(&timeInfo);

// Topic publish (ESP → Backend)
std::vector<String> topicPublish = {"GREENHOUSE","ENVIRONMENT"};

// Topic subscribe (Backend → ESP) — truyền vào MQTTMODULE
std::vector<String> topicSubscribe = {"GreenHouse-To-ESP8266"};

void setup(){
    initHardware(timeInfo,lightInfo);
    Serial.println();
    Serial.println("Welcome to Server");
}

static unsigned long lastTimeUpdateSensor = 0;
static unsigned long lastTimeUpdateDevice = 0;
static unsigned long lastTimeReconnect = 0;
static unsigned long lastTimeMQTTPublish = 0;

void loop(){
    if(millis() - lastTimeReconnect >= RECONNECT_INTERVAL){
        lastTimeReconnect = millis();
        reconnectModule();
    }
    if(millis() - lastTimeUpdateSensor >= SENSOR_INTERVAL){
        lastTimeUpdateSensor = millis();
        readSensors(sensor);
        lightInfo.update(sensor.light_lux);
        automationController(sensor,device,lightInfo,timeInfo);
        Serial << sensor;
        Serial.println();
    }
    if(millis() - lastTimeUpdateDevice >= DEVICE_INTERVAL){
        lastTimeUpdateDevice = millis();
        applyOutputs(device);
    }
    if(millis() - lastTimeMQTTPublish >= MQTTPUBLISH_INTERVAL){
        lastTimeMQTTPublish = millis();
        mqtt_publish(topicPublish[0],sensor);
        mqtt_publish(topicPublish[1],sensor);
    }
    mqttLoop();
}