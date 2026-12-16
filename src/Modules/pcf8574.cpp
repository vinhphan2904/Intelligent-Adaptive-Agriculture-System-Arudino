#include "Modules/pcf8574.h"

PCF8574MODULE::PCF8574MODULE(uint8_t address,uint8_t tca_channel,TCA9548AMODULE* tca):pcf(address){
    this->address = address;
    this->tca_channel = tca_channel;
    this->tca = tca;
    this->connected = false;
}

bool PCF8574MODULE::begin(){
    if(this->reconnect()) return true;
    return false;    
}


bool PCF8574MODULE::reconnect(){
    if(!this->tca->select_channel(this->tca_channel)){
        this->connected = false;
        return false;
    }

    Wire.beginTransmission(this->address);
    
    if(Wire.endTransmission() != 0){
        this->connected = false;
        return false;
    }
    for(uint8_t pin = 0;pin < 8;pin++){
        this->pcf.pinMode(pin,OUTPUT);
    } 
    this->pcf.begin();
    this->connected = true;
    return true;
}


bool PCF8574MODULE::write(uint8_t pcf_channel,uint8_t MODE){
    if(!this->connected) return false;
    if(pcf_channel > 7) return false;
    if(!this->tca->select_channel(this->tca_channel)) return false;
    this->pcf.digitalWrite(pcf_channel,MODE);
    return true;
}

bool PCF8574MODULE::isConnected(){
    return this->connected;
}