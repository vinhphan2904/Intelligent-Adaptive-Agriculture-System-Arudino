#include <Modules/mqtt.h>
#include <ArduinoJson.h>

// =====================================================
// POWER STATE
// =====================================================
static const char* ALL_DEVICES[] = {
    "fan", "pump", "led", "misting", "window"
};

struct DeviceState {
    bool powered;
    bool hasOverride;
    bool overrideStatus;
};

static DeviceState deviceStates[5] = {
    { true, false, false },  // fan     — powered, KHÔNG override
    { true, false, false },  // pump    — powered, KHÔNG override
    { true, false, false },  // led     — powered, KHÔNG override
    { true, false, false },  // misting — powered, KHÔNG override
    { true, false, false },  // window  — powered, KHÔNG override
};

static int deviceIndex(const String& device) {
    for (int i = 0; i < 5; i++) {
        if (device == ALL_DEVICES[i]) return i;
    }
    return -1;
}

bool isDevicePowered(const String& device) {
    int idx = deviceIndex(device);
    if (idx < 0) return false;
    return deviceStates[idx].powered;
}

void setDevicePowered(const String& device, bool powered) {
    int idx = deviceIndex(device);
    if (idx < 0) return;
    deviceStates[idx].powered = powered;
    if (!powered) {
        deviceStates[idx].hasOverride = false;
    }
}

void powerAllDevicesOff() {
    for (int i = 0; i < 5; i++) {
        deviceStates[i].powered = false;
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

static void setManualOverride(const String& device, bool status) {
    int idx = deviceIndex(device);
    if (idx < 0) return;
    deviceStates[idx].hasOverride = true;
    deviceStates[idx].overrideStatus = status;
}

// =====================================================
// CALLBACK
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

    if (type == "power_on") {
        String device = doc["device"] | "";
        setDevicePowered(device, true);
        Serial.print("Power ON: ");
        Serial.println(device);
    }
    else if (type == "power_off") {
        String device = doc["device"] | "";
        setDevicePowered(device, false);
        Serial.print("Power OFF: ");
        Serial.println(device);
    }
    else if (type == "power_all_off") {
        powerAllDevicesOff();
        Serial.println("Power ALL OFF");
    }
    else if (type == "device_control") {
        String device = doc["device"] | "";
        bool status = doc["status"] | false;

        if (isDevicePowered(device)) {
            setManualOverride(device, status);
            Serial.print("Manual override ");
            Serial.print(device);
            Serial.print(" = ");
            Serial.println(status ? "ON" : "OFF");
        } else {
            Serial.print("Device unpowered, ignore: ");
            Serial.println(device);
        }
    }
    else if (type == "clear_override") {
        String device = doc["device"] | "";
        int idx = deviceIndex(device);
        if (idx >= 0) {
            deviceStates[idx].hasOverride = false;
            Serial.print("Clear override: ");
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
    // ⚠️ QUAN TRỌNG: set server + callback TRƯỚC khi thử WiFi
    // → dù WiFi ban đầu fail, khi WiFi auto-reconnect sau đó
    //   thì MQTT vẫn hoạt động được
    this->mqttClient.setServer(this->mqtt_server, this->mqtt_port);
    this->mqttClient.setCallback(mqttCallback);

    bool connectWifi = this->setupWiFi();

    if (!connectWifi) {
        Serial.println("WiFi init failed - will retry in loop");
        return true;  // Return true để loop tiếp tục
    }

    bool connectMqtt = this->setupMqttClient();
    if (!connectMqtt) {
        Serial.println("MQTT init failed - will retry in loop");
    }

    return true;
}

bool MQTTMODULE::setupWiFi(){
    Serial.print("Connecting to WiFi");

    WiFi.persistent(false);
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(this->SSID, this->PassWord);

    unsigned long start = millis();

    // Tăng timeout 15s → 30s
    while(WiFi.status() != WL_CONNECTED){
        if(millis() - start >= 30000){
            Serial.println("\nWiFi connection failed! Will retry in loop.");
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

        // Manual WiFi retry mỗi 30s
        static unsigned long lastWiFiRetry = 0;
        if (millis() - lastWiFiRetry > 30000) {
            lastWiFiRetry = millis();
            Serial.println("WiFi lost - retrying...");
            WiFi.disconnect();
            delay(100);
            WiFi.begin(this->SSID, this->PassWord);
        }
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

void setManualOverrideExternal(const String& device, bool status) {
    setManualOverride(device, status);
}

bool MQTTMODULE::isConnected(){
    return this->connected;
}

void MQTTMODULE::publish(String topic,String message){
    bool result = this->mqttClient.publish(topic.c_str(),message.c_str());
    if (!result) {
        Serial.print("Publish failed: ");
        Serial.println(topic);
    }
    return;
}

String convertCallback(char* topic,byte* payload,unsigned int length){
    String message;
    for(unsigned int i = 0;i < length;i++){
        message += char(payload[i]);
    }
    return message;
}