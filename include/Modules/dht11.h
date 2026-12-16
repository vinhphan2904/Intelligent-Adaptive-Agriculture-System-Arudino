#ifndef DHT11_MODULE
#define DHT11_MODULE

#include <Arduino.h>
#include <DHT.h>

class DHTMODULE{
    private:
        DHT dht;
        uint8_t DHT_PIN;
        uint8_t DHT_TYPE;
        bool connected;
    public:
        DHTMODULE(uint8_t DHT_PIN,uint8_t DHT_TYPE);
        bool begin();
        float readTemperature();
        float readHumidity();
        bool isConnected();
        bool reconnect();
};


#endif
