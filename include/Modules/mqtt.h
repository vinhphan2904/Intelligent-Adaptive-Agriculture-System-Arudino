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
// LOCK / UNLOCK STATE (dùng chung toàn cục)
// =====================================================
// device name -> unlocked (true = cho phép điều khiển tay)
bool isDeviceUnlocked(const String& device);
void setDeviceUnlocked(const String& device, bool unlocked);
void lockAllDevices();

// Manual override value (chỉ có hiệu lực khi device đang unlocked)
bool hasManualOverride(const String& device);
bool getManualOverride(const String& device);
void clearManualOverride(const String& device);

#endif