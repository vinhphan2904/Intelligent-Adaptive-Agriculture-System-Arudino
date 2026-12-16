#ifndef TCA9548A_MODULE
#define TCA9548A_MODULE

#include <Arduino.h>

class TCA9548AMODULE{
    private:
        uint8_t SDA;
        uint8_t SCL;
        uint8_t address;
        bool connected;
    public:
        TCA9548AMODULE(
            uint8_t SDA,
            uint8_t SCL,
            uint8_t address
        );
        bool begin();
        bool reconnect();
        bool select_channel(uint8_t tca_channel);
        bool isConnected();
};

#endif