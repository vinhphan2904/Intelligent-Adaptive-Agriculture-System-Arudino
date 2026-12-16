#ifndef CD74HC4067_MODULE
#define CD74HC4067_MODULE

#include <Arduino.h>
#include <Modules/pcf8574.h>

class CD74HC4067MODULE{
    private:
        PCF8574MODULE* pcf;
        uint8_t S0;
        uint8_t S1;
        uint8_t S2;
        uint8_t S3;
        uint8_t SIG;
        bool connected;
    public:
        CD74HC4067MODULE(uint8_t S0,uint8_t S1,uint8_t S2,uint8_t S3,uint8_t SIG,PCF8574MODULE* pcf);
        bool begin();
        int read(uint8_t pin);
        bool isConnected();
        bool reconnect();
};


#endif