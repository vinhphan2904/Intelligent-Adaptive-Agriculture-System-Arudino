#ifndef L298N_MODULE
#define L298N_MODULE

#include <Arduino.h>
#include "Modules/pcf8574.h"

class L298NMODULE{
    private:
        PCF8574MODULE* pcf;
        uint8_t IN1;
        uint8_t IN2;
        uint8_t EN;

    public: 
        L298NMODULE(uint8_t IN1,uint8_t IN2,uint8_t EN,PCF8574MODULE* pcf);
        bool begin();
        void forward(uint16_t PWM);
        void backward(uint16_t PWM);
        void stop();
        void brake();
};

#endif
