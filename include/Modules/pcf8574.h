#ifndef PCF8574_MODULE
#define PCF8574_MODULE

#include <Arduino.h>
#include <PCF8574.h>
#include <Modules/tca9548a.h>

class PCF8574MODULE{
    private:
        PCF8574 pcf;
        TCA9548AMODULE* tca;

        uint8_t address;
        uint8_t tca_channel;

        bool connected;
    public:

        PCF8574MODULE(uint8_t address,uint8_t tca_channel,TCA9548AMODULE* tca);
        bool begin();
        bool reconnect();
        bool write(uint8_t pcf_channel,uint8_t MODE);
        bool isConnected();
};

#endif
