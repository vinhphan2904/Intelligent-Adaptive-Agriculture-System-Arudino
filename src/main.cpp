#include "Controller/midware_adapter.h"
#include "Data/sensor_data.h"
#include "Data/device_status.h"
#include "Config/config_threshold.h"
#include "Controller/automation_controller.h"
#include <vector>
#include "Modules/time_module.h"
#include "Modules/dayly_light.h"
#include "Modules/mqtt.h"

SensorData sensor;
DeviceStatus device;
TIMEMODULE timeInfo;
DAILY_LIGHT lightInfo(&timeInfo);

// Topic publish (ESP → Backend)
std::vector<String> topicPublish = {"GREENHOUSE","ENVIRONMENT","WEATHER","DEVICE_STATE"};

// Topic subscribe (Backend → ESP)
std::vector<String> topicSubscribe = {"GreenHouse-To-ESP8266"};

// =====================================================
// TERMINAL COMMAND HANDLER
// =====================================================
void handleSerialCommand() {
    if (Serial.available() == 0) return;

    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd.length() == 0) return;

    Serial.print("Command: ");
    Serial.println(cmd);

    bool state = false;
    String name = "";

    if (cmd.endsWith("_ON")) {
        state = true;
        name = cmd.substring(0, cmd.length() - 3);
    } else if (cmd.endsWith("_OFF")) {
        state = false;
        name = cmd.substring(0, cmd.length() - 4);
    } else {
        Serial.println("Invalid format. Use <NAME>_ON or <NAME>_OFF");
        return;
    }
    if (cmd == "CURTAIN_AUTO" || cmd == "curtain_auto") {
        clearCurtainManualOverride();
        Serial.println("Curtain → AUTO mode (cleared override)");
        return;
    }

    name.toLowerCase();

    if (name == "pump_rain" || name == "pump") {
        setDevicePowered("pump", true);
        setManualOverrideExternal("pump", state);
        Serial.printf("pump_rain = %d\n", state);
    }
    else if (name == "pump_storage") {
        device.pump_storage = state;
        Serial.printf("pump_storage = %d\n", state);
    }
    else if (name == "fan") {
        setDevicePowered("fan", true);
        setManualOverrideExternal("fan", state);
        Serial.printf("fan = %d\n", state);
    }
    else if (name == "led") {
        setDevicePowered("led", true);
        setManualOverrideExternal("led", state);
        Serial.printf("led = %d\n", state);
    }
    else if (name == "mist" || name == "misting") {
        setDevicePowered("misting", true);
        setManualOverrideExternal("misting", state);
        Serial.printf("mist = %d\n", state);
    }
    else if (name == "window") {
        setDevicePowered("window", true);
        setManualOverrideExternal("window", state);
        Serial.printf("window = %d\n", state);
    }
    else if (name == "window_rain") {
        device.window_rain = state;
        Serial.printf("window_rain = %d\n", state);
    }
    else if (name == "curtain") {
        if (!device.curtain_status) {
            setCurtainManualOverride(state);
            device.curtain_target = state;
            device.curtain_status = true;
            Serial.printf("curtain target = %d (MANUAL), running...\n", state);
        } else {
            Serial.println("curtain busy, wait until motor finishes");
        }
    }
    else {
        Serial.print("Unknown device: ");
        Serial.println(name);
    }
}

void setup(){
    initHardware(timeInfo,lightInfo);
    Serial.println();
    Serial.println("Welcome to Server");
    Serial.println("Terminal commands: <NAME>_ON / <NAME>_OFF");
}

static unsigned long lastTimeUpdateSensor = 0;
static unsigned long lastTimeUpdateDevice = 0;
static unsigned long lastTimeReconnect = 0;
static unsigned long lastTimeMQTTPublish = 0;

void loop(){
    timeInfo.update();   // ← THÊM DÒNG NÀY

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
        mqtt_publish(topicPublish[0],sensor,device);   // GREENHOUSE
        mqtt_publish(topicPublish[1],sensor,device);   // ENVIRONMENT
        mqtt_publish(topicPublish[2],sensor,device);   // WEATHER
        mqtt_publish(topicPublish[3],sensor,device);   // DEVICE_STATE
    }
    handleSerialCommand();
    mqttLoop();
}