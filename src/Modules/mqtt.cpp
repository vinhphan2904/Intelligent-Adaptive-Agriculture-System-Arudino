#include <Modules/mqtt.h>
#include <ArduinoJson.h>

// =====================================================
// LOCK / UNLOCK STATE
// =====================================================
static const char* ALL_DEVICES[] = {
    "fan", "pump", "led", "misting", "window"
};

struct DeviceState {
    bool unlocked;
    bool hasOverride;
    bool overrideStatus;
};

// Map đơn giản: 5 thiết bị cố định
static DeviceState deviceStates[5] = {
    { false, false, false },  // fan
    { false, false, false },  // pump
    { false, false, false },  // led
    { false, false, false },  // misting
    { false, false, false },  // window
};

static int deviceIndex(const String& device) {
    for (int i = 0; i < 5; i++) {
        if (device == ALL_DEVICES[i]) return i;
    }
    return -1;
}

bool isDeviceUnlocked(const String& device) {
    int idx = deviceIndex(device);
    if (idx < 0) return false;
    return deviceStates[idx].unlocked;
}

void setDeviceUnlocked(const String& device, bool unlocked) {
    int idx = deviceIndex(device);
    if (idx < 0) return;
    deviceStates[idx].unlocked = unlocked;
    if (!unlocked) {
        deviceStates[idx].hasOverride = false;
    }
}

void lockAllDevices() {
    for (int i = 0; i < 5; i++) {
        deviceStates[i].unlocked = false;
        deviceStates[i].hasOverride = false;
    }
}

bool hasManualOverride(const String& device) {
    int idx = deviceIndex(device);
    if (idx < 0) return false;
    return deviceStates[idx].hasOverride;
}

bool getManualOverride(const String& device) {
    int idx = deviceIndex(device);
    if (idx < 0) return false;
    return deviceStates[idx].overrideStatus;
}

void clearManualOverride(const String& device) {
    int idx = deviceIndex(device);
    if (idx < 0) return;
    deviceStates[idx].hasOverride = false;
}

static void setManualOverride(const String& device, bool status) {
    int idx = deviceIndex(device);
    if (idx < 0) return;
    deviceStates[idx].hasOverride = true;
    deviceStates[idx].overrideStatus = status;
}

// =====================================================
// CALLBACK XỬ LÝ LỆNH TỪ WEB
// =====================================================
void mqttCallback(char* topic, byte* payload, unsigned int length) {
    String message = convertCallback(topic, payload, length);
    Serial.print("MQTT RX [");
    Serial.print(topic);
    Serial.print("]: ");
    Serial.println(message);

    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, message);
    if (err) {
        Serial.print("JSON parse error: ");
        Serial.println(err.c_str());
        return;
    }

    String type = doc["type"] | "";

    if (type == "unlock") {
        String device = doc["device"] | "";
        setDeviceUnlocked(device, true);
        Serial.print("Unlock: ");
        Serial.println(device);
    }
    else if (type == "lock") {
        String device = doc["device"] | "";
        setDeviceUnlocked(device, false);
        Serial.print("Lock: ");
        Serial.println(device);
    }
    else if (type == "lock_all") {
        lockAllDevices();
        Serial.println("Lock all devices");
    }
    else if (type == "device_control") {
        String device = doc["device"] | "";
        bool status = doc["status"] | false;

        // Chỉ cho phép nếu đang unlock
        if (isDeviceUnlocked(device)) {
            setManualOverride(device, status);
            Serial.print("Manual override ");
            Serial.print(device);
            Serial.print(" = ");
            Serial.println(status ? "ON" : "OFF");
        } else {
            Serial.print("Device locked, ignore: ");
            Serial.println(device);
        }
    }
}

// =====================================================
// MQTT MODULE
// =====================================================
MQTTMODULE::MQTTMODULE(const char* SSID,const char* PassWord,const char* ClientID,const char* mqtt_server,int mqtt_port,std::vector<String>Subcribe):mqttClient(tcp){
    this->SSID = SSID;
    this->PassWord = PassWord;
    this->ClientID = ClientID;
    this->mqtt_server = mqtt_server;
    this->mqtt_port = mqtt_port;
    this->subcribe = Subcribe;
    this->connected = false;
}

bool MQTTMODULE::begin(){
    bool connectWifi = this->setupWiFi();
    if(!connectWifi) return false;
    if(connectWifi){
        this->mqttClient.setServer(this->mqtt_server,this->mqtt_port);
        this->mqttClient.setCallback(mqttCallback);
    }
    bool connectMqtt = this->setupMqttClient();
    if(!connectMqtt) return false;
    return true;
}

bool MQTTMODULE::setupWiFi(){
    Serial.print("Connecting to WiFi");

    WiFi.setAutoReconnect(true);
    WiFi.begin(this->SSID, this->PassWord);

    unsigned long start = millis();

    while(WiFi.status() != WL_CONNECTED){
        if(millis() - start >= 15000){
            Serial.println("\nWiFi connection failed!");
            return false;
        }

        Serial.print(".");
        delay(500);
    }

    Serial.println("\nConnected WiFi");
    Serial.println(WiFi.localIP());

    return true;
}

void MQTTMODULE::loop(){
    if(WiFi.status() != WL_CONNECTED){
        connected = false;
        return;
    }

    if(!mqttClient.connected()){
        connected = false;
        reconnectMqttClient();
        return;
    }

    connected = true;
    mqttClient.loop();
}

bool MQTTMODULE::setupMqttClient(){
    bool connect = mqttClient.connect(this->ClientID);
    if(connect){
        this->connected = true;
        for(const String& x : this->subcribe){
            this->mqttClient.subscribe(x.c_str());
        }
        return true;
    }
    return false;
}

bool MQTTMODULE::reconnectMqttClient(){
    this->connected = false;
    if(millis() - this->lastTime > 5000){
        this->lastTime = millis();
        bool connect = mqttClient.connect(this->ClientID);
        if(connect){
            this->connected = true;
            for(const String& x : this->subcribe){
                this->mqttClient.subscribe(x.c_str());
            }
            return true;
        }
    }
    return false;
}

bool MQTTMODULE::isConnected(){
    return this->connected;
}

void MQTTMODULE::publish(String topic,String message){
    this->mqttClient.publish(topic.c_str(),message.c_str());
    return;
}

String convertCallback(char* topic,byte* payload,unsigned int length){
    String message;
    for(unsigned int i = 0;i < length;i++){
        message += char(payload[i]);
    }
    return message;
}