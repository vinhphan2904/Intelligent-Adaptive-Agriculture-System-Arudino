
#include "../Data/sensor_data.h"
#include "../Data/device_status.h"
#include "../Config/config_threshold.h"
#include "../Controller/midware_adapter.h"

#include <vector>
#include <cmath>
#include <Wire.h>
#include <ArduinoJson.h>

#include "Modules/mqtt.h"
#include "Modules/esp_function.h"
#include "Modules/tca9548a.h"
#include "Modules/cd74hc4067.h"
#include "Modules/pcf8574.h"
#include "Modules/pca9685.h"
#include "Modules/l298n.h"
#include "Modules/dht11.h"
#include "Modules/bh1750.h"
#include "Modules/dayly_light.h"

// =====================================================
// HARDWARE CONFIGURATION
// =====================================================

// TCA9548A
#define SDA D2
#define SCL D1
#define TCA_ADDRESS 0x70

// PCF8574
#define PCF_1_ADDRESS 0x20
#define PCF_1_TCA_CHANNEL 0

#define PCF_2_ADDRESS 0x21
#define PCF_2_TCA_CHANNEL 1

// CD74HC4067
#define S0 0
#define S1 1
#define S2 2
#define S3 3
#define SIG A0

// PCA9685
#define PCA_TCA_CHANNEL 2
#define PCA_ADDRESS 0x40
#define PCA_FREQUENCY 50

// MOTOR 1
#define MOTOR_1_IN1 4
#define MOTOR_1_IN2 5
#define MOTOR_1_EN D5

// MOTOR 2
#define MOTOR_2_IN1 6
#define MOTOR_2_IN2 7
#define MOTOR_2_EN D6

// MOTOR 3
#define MOTOR_3_IN1 0
#define MOTOR_3_IN2 1
#define MOTOR_3_EN D7

// DEVICES
#define PUMP_RAIN D8
#define PUMP_STORAGE 3
#define FAN 4
#define LED 5
#define MIST 6

// DHT11
#define DHT11_IN_HOUSE D3
#define DHT11_OUT_HOUSE D4
#define DHT11_TYPE DHT11

// BH1750
#define BH1750_TCA_CHANNEL 3
#define BH1750_ADDRESS 0x23

// SENSORS
#define SOIL_MOISTURE_1 0
#define SOIL_MOISTURE_2 1
#define SOIL_MOISTURE_3 2

#define WATER_LEVEL 6
#define RAIN_WARNING 4

// PCA CHANNEL
#define WINDOW_RAIN_PCA_CHANNEL 0
#define WINDOW_LEFT_PCA_CHANNEL 1
#define WINDOW_RIGHT_PCA_CHANNEL 2


// =====================================================
// MQTT CONFIGURATION
// =====================================================

std::vector<String> subcribe = {
    "GreenHouse-To-ESP8266"
};

#define SSID "Tap Hoa"
#define password "taphoa2017"

#define MQTT_Server "192.168.1.8"
#define MQTT_Port 1883
#define MQTT_Client "GreenHouse"


// =====================================================
// INITIALIZE MODULES
// =====================================================

MQTTMODULE MqttClient(
    SSID, password,
    MQTT_Client,
    MQTT_Server,
    MQTT_Port,
    subcribe
);

ESP8266MODULE esp;

TCA9548AMODULE tca(
    SDA, SCL,
    TCA_ADDRESS
);

PCF8574MODULE pcf_1(
    PCF_1_ADDRESS,
    PCF_1_TCA_CHANNEL,
    &tca
);

PCF8574MODULE pcf_2(
    PCF_2_ADDRESS,
    PCF_2_TCA_CHANNEL,
    &tca
);

CD74HC4067MODULE cd74(
    S0, S1, S2, S3,
    SIG,
    &pcf_1
);

PCA9685MODULE pca(
    PCA_ADDRESS,
    PCA_TCA_CHANNEL,
    PCA_FREQUENCY,
    &tca
);

L298NMODULE motor_1(
    MOTOR_1_IN1,
    MOTOR_1_IN2,
    MOTOR_1_EN,
    &pcf_1
);

L298NMODULE motor_2(
    MOTOR_2_IN1,
    MOTOR_2_IN2,
    MOTOR_2_EN,
    &pcf_1
);

L298NMODULE motor_3(
    MOTOR_3_IN1,
    MOTOR_3_IN2,
    MOTOR_3_EN,
    &pcf_2
);

DHTMODULE dht_in_house(
    DHT11_IN_HOUSE,
    DHT11_TYPE
);

DHTMODULE dht_out_house(
    DHT11_OUT_HOUSE,
    DHT11_TYPE
);

BH1750MODULE light_insensity(
    BH1750_TCA_CHANNEL,
    BH1750_ADDRESS,
    &tca
);



// =====================================================
// OUTPUT STATE MANAGEMENT
// =====================================================

// CURTAIN
static bool curtain_running = false;
static bool curtain_direction = false;

static unsigned long lastTime_curtain = 0;

static bool motor1_active = false;
static bool motor2_active = false;
static bool motor3_active = false;


// WINDOW RAIN
static bool window_rain_running = false;
static bool window_rain_target = false;
static unsigned long lastTime_window_rain = 0;

// WINDOW LEFT + RIGHT
static bool window_running = false;
static bool window_target = false;
static unsigned long lastTime_window = 0;


// =====================================================
// INITIALIZE HARDWARE
// =====================================================

void initHardware(TIMEMODULE &time,DAILY_LIGHT &light) {

    Serial.begin(9600);

    pinMode(PUMP_RAIN, OUTPUT);
    digitalWrite(PUMP_RAIN, LOW); 

    time.begin();
    light.reset();
    if (MqttClient.begin())
        Serial.println("MQTT Successful");
    else
        Serial.println("MQTT Failed");

    if (tca.begin())
        Serial.println("TCA Successful");
    else
        Serial.println("TCA Failed");

    if (pcf_1.begin())
        Serial.println("PCF_1 Successful");
    else
        Serial.println("PCF_1 Failed");

    if (pcf_2.begin())
        Serial.println("PCF_2 Successful");
    else
        Serial.println("PCF_2 Failed");

    if (pca.begin())
        Serial.println("PCA Successful");
    else
        Serial.println("PCA Failed");

    if (motor_1.begin())
        Serial.println("Motor_1 Successful");
    else
        Serial.println("Motor_1 Failed");

    if (motor_2.begin())
        Serial.println("Motor_2 Successful");
    else
        Serial.println("Motor_2 Failed");

    if (motor_3.begin())
        Serial.println("Motor_3 Successful");
    else
        Serial.println("Motor_3 Failed");

    if (dht_in_house.begin())
        Serial.println("DHT_in_house Successful");
    else
        Serial.println("DHT_in_house Failed");

    if (dht_out_house.begin())
        Serial.println("DHT_out_house Successful");
    else
        Serial.println("DHT_out_house Failed");

    if (light_insensity.begin())
        Serial.println("Light_insensity Successful");
    else
        Serial.println("Light_insensity Failed");

    if (cd74.begin())
        Serial.println("CD74 Successful");
    else
        Serial.println("CD74 Failed");

    Serial.println("Pump_rain Successful");
    Serial.println("Pump_storage Successful");
    Serial.println("Fan Successful");
    Serial.println("LED Successful");
    Serial.println("Sensors Successful");

    Serial.println();
}


// =====================================================
// MQTT LOOP
// =====================================================

void mqttLoop() {
    MqttClient.loop();
}


// =====================================================
// READ SENSORS
// =====================================================

void readSensors(SensorData &sensor) {

    sensor.humidity_inside =
        dht_in_house.readHumidity();

    sensor.temperature_inside =
        dht_in_house.readTemperature();

    sensor.humidity_outside =
        dht_out_house.readHumidity();

    sensor.temperature_outside =
        dht_out_house.readTemperature();

    sensor.light_lux =
        light_insensity.read();


    // SOIL MOISTUR

    sensor.soil_1 = cd74.read(SOIL_MOISTURE_1);
    sensor.soil_2 = cd74.read(SOIL_MOISTURE_2);
    sensor.soil_3 = cd74.read(SOIL_MOISTURE_3);

    int totalSoil = 0;
    int validSoil = 0;

    if (sensor.soil_1 >= 0) {
        totalSoil += sensor.soil_1;
        validSoil++;
    }

    if (sensor.soil_2 >= 0) {
        totalSoil += sensor.soil_2;
        validSoil++;
    }

    if (sensor.soil_3 >= 0) {
        totalSoil += sensor.soil_3;
        validSoil++;
    }

    sensor.soil_average = validSoil > 0
        ? (double)totalSoil / validSoil
        : NAN;

    if (isfinite(sensor.soil_average)) {
        sensor.soil_percent = constrain(
            100.0 * (SOIL_DRY_RAW - sensor.soil_average)
                  / (SOIL_DRY_RAW - SOIL_WET_RAW),
            0.0, 100.0
        );
    } else {
        sensor.soil_percent = NAN;
    }
    // WATER LEVEL

// WATER LEVEL
    sensor.water_raw = cd74.read(WATER_LEVEL);

    if (sensor.water_raw >= 0) {
        sensor.water_percent = constrain(
            map(
                sensor.water_raw,
                WATER_EMPTY_RAW,
                WATER_FULL_RAW,
                0,
                100
            ),
            0,
            100
        );
    }
    else {
        sensor.water_percent = NAN;
    }


    // RAIN SENSOR

    sensor.rain_raw = cd74.read(RAIN_WARNING);

    sensor.raining =
        sensor.rain_raw >= 0 &&
        sensor.rain_raw < RAIN_THRESHOLD;
}


// =====================================================
// APPLY OUTPUTS
// =====================================================

void applyOutputs(DeviceStatus &status) {

    // -------------------------------------------------
    // PUMP RAIN
    // -------------------------------------------------

    // -------------------------------------------------
    // PUMP RAIN — D8 trực tiếp (KHÔNG qua PCF)
    // -------------------------------------------------

    digitalWrite(
        PUMP_RAIN,
        status.pump_rain ? HIGH : LOW   // active-LOW (đồng bộ với relay khác)
    );


    // -------------------------------------------------
    // PUMP STORAGE
    // -------------------------------------------------

    pcf_2.write(
        PUMP_STORAGE,
        status.pump_storage ? LOW : HIGH
    );


    // -------------------------------------------------
    // FAN
    // -------------------------------------------------

    pcf_2.write(
        FAN,
        status.fan ? LOW : HIGH
    );


    // -------------------------------------------------
    // LED
    // -------------------------------------------------

    pcf_2.write(
        LED,
        status.led ? LOW : HIGH
    );


    // -------------------------------------------------
    // MIST
    // -------------------------------------------------

    pcf_2.write(
        MIST,
        status.mist ? LOW : HIGH
    );


    // =================================================
    // WINDOW RAIN
    // =================================================

// =================================================
// WINDOW RAIN
// =================================================

// START WINDOW RAIN
    if (!window_rain_running && status.window_rain != status.window_rain_status) {
        // Lock target
        window_rain_target = status.window_rain;

        // Record starting time
        lastTime_window_rain = millis();

        // Start servo
        if (window_rain_target) {
            pca.open(
                WINDOW_RAIN_PCA_CHANNEL,
                WINDOW_RAIN_START_ANGLE,
                WINDOW_RAIN_END_ANGLE
            );
        }
        else {
            pca.close(
                WINDOW_RAIN_PCA_CHANNEL,
                WINDOW_RAIN_START_ANGLE,
                WINDOW_RAIN_END_ANGLE
            );
        }

        window_rain_running = true;
    }


    // MONITOR WINDOW RAIN
    if (window_rain_running) {

        unsigned long elapsed =
            millis() - lastTime_window_rain;

        if (elapsed >= WINDOW_RAIN_DURATION) {

            // Update current state
            status.window_rain_status = window_rain_target;

            // Finish
            window_rain_running = false;
        }
    }
    // =================================================
    // WINDOW LEFT + RIGHT
    // =================================================
    // START WINDOW
    if (!window_running && status.window_left != status.window_status
    ) {
        // Lock target
        window_target = status.window_left;

        // Record starting time
        lastTime_window = millis();

        // Start both servos
        if (window_target) {

            pca.open(
                WINDOW_LEFT_PCA_CHANNEL,
                WINDOW_LEFT_START_ANGLE,
                WINDOW_LEFT_END_ANGLE
            );

            pca.open(
                WINDOW_RIGHT_PCA_CHANNEL,
                WINDOW_RIGHT_START_ANGLE,
                WINDOW_RIGHT_END_ANGLE
            );
        }
        else {

            pca.close(
                WINDOW_LEFT_PCA_CHANNEL,
                WINDOW_LEFT_START_ANGLE,
                WINDOW_LEFT_END_ANGLE
            );

            pca.close(
                WINDOW_RIGHT_PCA_CHANNEL,
                WINDOW_RIGHT_START_ANGLE,
                WINDOW_RIGHT_END_ANGLE
            );
        }

        window_running = true;
    }


    // MONITOR WINDOW
    if (window_running) {

        unsigned long elapsed =
            millis() - lastTime_window;

        if (elapsed >= WINDOW_DURATION) {

            // Update current state
            status.window_status = window_target;

            // Finish
            window_running = false;
        }
    }

    // =================================================
    // CURTAIN - MOTOR 1, 2, 3
    // =================================================

    // START CURTAIN
    if (status.curtain_status && !curtain_running) {

        // Lock direction
        curtain_direction = status.curtain_target;

        // Record starting time
        lastTime_curtain = millis();

        // Activate all motors
        motor1_active = true;
        motor2_active = true;
        motor3_active = true;

        curtain_running = true;

        // Start all motors simultaneously
        if (curtain_direction) {

            motor_1.forward(MOTOR_1_PWM);
            motor_2.forward(MOTOR_2_PWM);
            motor_3.forward(MOTOR_3_PWM);

        }
        else {

            motor_1.backward(MOTOR_1_PWM);
            motor_2.backward(MOTOR_2_PWM);
            motor_3.backward(MOTOR_3_PWM);

        }
    }


    // MONITOR CURTAIN
    if (curtain_running) {

        unsigned long elapsed = millis() - lastTime_curtain;


        // ---------------------------------------------
        // FORWARD
        // ---------------------------------------------

        if (curtain_direction) {

            if (
                motor1_active &&
                elapsed >= MOTOR_1_THRESHOLD_FORWARD
            ) {

                motor_1.brake();
                motor1_active = false;

            }

            if (
                motor2_active &&
                elapsed >= MOTOR_2_THRESHOLD_FORWARD
            ) {

                motor_2.brake();
                motor2_active = false;

            }

            if (
                motor3_active &&
                elapsed >= MOTOR_3_THRESHOLD_FORWARD
            ) {

                motor_3.brake();
                motor3_active = false;

            }

        }


        // ---------------------------------------------
        // BACKWARD
        // ---------------------------------------------

        else {

            if (
                motor1_active &&
                elapsed >= MOTOR_1_THRESHOLD_BACKWARD
            ) {

                motor_1.brake();
                motor1_active = false;

            }

            if (
                motor2_active &&
                elapsed >= MOTOR_2_THRESHOLD_BACKWARD
            ) {

                motor_2.brake();
                motor2_active = false;

            }

            if (
                motor3_active &&
                elapsed >= MOTOR_3_THRESHOLD_BACKWARD
            ) {

                motor_3.brake();
                motor3_active = false;

            }

        }


        // ---------------------------------------------
        // FINISH CURTAIN
        // ---------------------------------------------

        if (
            !motor1_active &&
            !motor2_active &&
            !motor3_active
        ) {

            curtain_running = false;

            status.curtain_status = false;

        }
    }
}


// =====================================================
// RECONNECT MODULES
// =====================================================

void reconnectModule() {

    if (!tca.isConnected()) {
        tca.reconnect();
    }

    if (!dht_in_house.isConnected()) {
        dht_in_house.reconnect();
    }

    if (!dht_out_house.isConnected()) {
        dht_out_house.reconnect();
    }

    if (!pcf_1.isConnected()) {
        pcf_1.reconnect();
    }

    if (!pcf_2.isConnected()) {
        pcf_2.reconnect();
    }

    if (!pca.isConnected()) {
        pca.reconnect();
    }

    if (!cd74.isConnected()) {
        cd74.reconnect();
    }

    if (!light_insensity.isConnected()) {
        light_insensity.reconnect();
    }
}


// =====================================================
// MQTT PUBLISH
// =====================================================

// =====================================================
// MQTT PUBLISH
// =====================================================

void mqtt_publish(String topic, const SensorData& sensor, const DeviceStatus& device) {

    JsonDocument doc;

    if (topic == "GREENHOUSE") {
        doc["DEV_01"] = sensor.temperature_inside;
        doc["DEV_02"] = sensor.humidity_inside;
        doc["DEV_03"] = sensor.soil_percent;
        doc["DEV_04"] = sensor.light_lux;
    }
    else if (topic == "ENVIRONMENT") {
        doc["Độ ẩm không khí"] = sensor.humidity_outside;
        doc["Nhiệt độ"] = sensor.temperature_outside;
    }
    else if (topic == "WEATHER") {
        doc["status"] = sensor.raining ? "Mưa" : "Không mưa";
    }
    else if (topic == "DEVICE_STATE") {
        doc["fan"] = device.fan;
        doc["pump"] = device.pump_rain;
        doc["led"] = device.led;
        doc["misting"] = device.mist;
        doc["window"] = device.window_left || device.window_right;
    }

    String message;
    serializeJson(doc, message);
    MqttClient.publish(topic, message);
}
