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

std::vector<String> topic = {"GREENHOUSE","ENVIRONMENT"};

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
        reconnectModule();
        lastTimeReconnect = millis();
    }
    if(millis() - lastTimeUpdateSensor >= SENSOR_INTERVAL){
        lastTimeUpdateSensor = millis();
        readSensors(sensor);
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
        mqtt_publish(topic[0],sensor);
        mqtt_publish(topic[1],sensor);
    }
    mqttLoop();
}
