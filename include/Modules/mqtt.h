#ifndef MQTT_MODULE
#define MQTT_MODULE

#include <Arduino.h>
#include <vector>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>

class MQTTMODULE{
    private:
        const char* SSID;
        const char* PassWord;
        const char* ClientID;

        const char* mqtt_server;
        int mqtt_port;

        unsigned int lastTime = 0;
        bool connected;
        std::vector<String> subcribe;

        WiFiClient tcp;
        PubSubClient mqttClient;
    public:
        MQTTMODULE(const char* SSID,const char* PassWord,const char* ClientID,const char* mqtt_server,int mqtt_port,std::vector<String> Subcribe);
        bool begin();
        bool setupWiFi();
        bool setupMqttClient();
        bool reconnectMqttClient();
        void loop();
        void publish(String topic,String message);
        bool isConnected();
};

void mqttCallback(char* topic, byte* payload, unsigned int length);
String convertCallback(char* topic,byte* payload,unsigned int length);

// =====================================================
// POWER STATE
// true = có nguồn (xanh) — chạy auto hoặc manual override
// false = tắt nguồn (xám) — không chạy gì cả, không override
// =====================================================
bool isDevicePowered(const String& device);
void setDevicePowered(const String& device, bool powered);
void powerAllDevicesOff();

// Manual override (chỉ có hiệu lực khi device đang powered)
bool hasManualOverride(const String& device);
bool getManualOverride(const String& device);

 // Expose cho terminal command
void setManualOverrideExternal(const String& device, bool status);
#endif