#ifndef PCA9685_MODULE
#define PCA9685_MODULE

#include <Arduino.h>
#include <Adafruit_PWMServoDriver.h>
#include <Modules/tca9548a.h>

class PCA9685MODULE{
    private:
        Adafruit_PWMServoDriver pca;

        uint8_t address;
        uint16_t frequency;
        uint8_t channel_tca;
        bool connected;

        TCA9548AMODULE* tca;

    public:
        PCA9685MODULE(
            uint8_t address,
            uint8_t tca_channel,
            uint16_t frequency,
            TCA9548AMODULE* tca
        );
        bool begin();
        void setPWM(uint8_t pwm_channel,uint8_t angle);
        bool isConnected();
        void open(uint8_t pwm_channel,uint8_t start_angle,uint8_t end_angle);
        void close(uint8_t pwm_channel,uint8_t start_angle,uint8_t end_angle);
        bool reconnect();
};

#endif