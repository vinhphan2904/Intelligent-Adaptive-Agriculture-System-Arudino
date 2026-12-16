#include "Modules/l298n.h"

L298NMODULE::L298NMODULE(uint8_t IN1,uint8_t IN2,uint8_t EN,PCF8574MODULE* pcf){
    this->IN1 = IN1;
    this->IN2 = IN2;
    this->EN = EN;
    this->pcf = pcf;
}

bool L298NMODULE::begin(){
    pinMode(this->EN,OUTPUT);
    analogWriteRange(1023);
    this->stop();
    return true;
}

void L298NMODULE::forward(uint16_t PWM){
    PWM = constrain(PWM,0,1023);
    this->pcf->write(this->IN1,HIGH);
    this->pcf->write(this->IN2,LOW);
    analogWrite(this->EN,PWM);
}

void L298NMODULE::backward(uint16_t PWM){
    PWM = constrain(PWM,0,1023);
    this->pcf->write(this->IN1,LOW);
    this->pcf->write(this->IN2,HIGH);
    analogWrite(this->EN,PWM);
}

void L298NMODULE::stop(){
    analogWrite(this->EN,0);
}

void L298NMODULE::brake(){
    this->pcf->write(IN1,HIGH);
    this->pcf->write(IN2,HIGH);
    analogWrite(this->EN,1023);

}
