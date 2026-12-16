#include <Arduino.h>
#include <Modules/tca9548a.h>
#include <Wire.h>

TCA9548AMODULE::TCA9548AMODULE(uint8_t SDA,uint8_t SCL,uint8_t address){
    this->SDA = SDA;
    this->SCL = SCL;
    this->address = address;
    this->connected = false;
}

bool TCA9548AMODULE::begin(){
    Wire.begin(this->SDA,this->SCL);
    Wire.beginTransmission(this->address);
    uint8_t error = Wire.endTransmission();
    if(error == 0){
        this->connected = true;
        return true;
    }
    else{
        this->connected = false;
        return false;
    }
}

bool TCA9548AMODULE::reconnect(){
    Wire.begin(this->SDA,this->SCL);
    Wire.beginTransmission(this->address);
    uint8_t error = Wire.endTransmission();
    if(error == 0){
        this->connected = true;
        return true;
    }
    else{
        this->connected = false;
        return false;
    }
}

bool TCA9548AMODULE::select_channel(uint8_t tca_channel){
    if(!this->connected) return false;
    if(tca_channel > 7) return false;
    Wire.beginTransmission(this->address);
    Wire.write(1 << tca_channel);
    uint8_t error = Wire.endTransmission();
    if(error == 0){
        return true;
    }
    else{
        return false;
    }
}

bool TCA9548AMODULE::isConnected(){
    return this->connected;
}