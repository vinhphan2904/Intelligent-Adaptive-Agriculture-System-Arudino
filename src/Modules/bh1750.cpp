#include "Modules/bh1750.h"


BH1750MODULE::BH1750MODULE(uint8_t tca_channel,uint8_t address,TCA9548AMODULE* tca):bh1750(address){
    this->tca_channel = tca_channel;
    this->address = address;
    this->tca = tca;
    this->connected = false;
}

bool BH1750MODULE::begin(){
    if(!this->tca->select_channel(this->tca_channel)) return false;
    bool connected = this->bh1750.begin();
    if(connected){
        this->connected = true;
        return true;
    }
    else{
        this->connected = false;
        return false;
    }
}

bool BH1750MODULE::reconnect(){
    if(!this->tca->select_channel(this->tca_channel)) return false;
    bool connected = this->bh1750.begin();
    if(connected){
        this->connected = true;
        return true;
    }
    else{
        this->connected = false;
        return false;
    }
}
float BH1750MODULE::read(){
    if(!this->connected) return -1;
    if(!this->tca->select_channel(this->tca_channel)) return -1;
    float light_lux = this->bh1750.readLightLevel();
    return light_lux;
}

bool BH1750MODULE::isConnected(){
    return this->connected;
}
