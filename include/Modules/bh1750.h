#ifndef BH1750_MODULE
#define BH1750_MODULE

#include <Arduino.h>
#include <BH1750.h>
#include <Modules/tca9548a.h>

class BH1750MODULE{
    private:
        BH1750 bh1750;
        uint8_t tca_channel;
        uint8_t address;
        bool connected;
        TCA9548AMODULE* tca;

    public:
        BH1750MODULE(
            uint8_t tca_channel,
            uint8_t address,
            TCA9548AMODULE* tca
        );
        bool begin();
        bool reconnect();
        float read();
        bool isConnected();
};
#endif