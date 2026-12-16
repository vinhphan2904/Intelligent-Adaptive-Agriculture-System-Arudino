#include <Modules/mqtt.h>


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

void mqttCallback(char* topic, byte* payload, unsigned int length){
    Serial.println(convertCallback(topic,payload,length));
}