#include <Modules/cd74hc4067.h>

CD74HC4067MODULE::CD74HC4067MODULE(uint8_t S0,uint8_t S1,uint8_t S2,uint8_t S3,uint8_t SIG,PCF8574MODULE* pcf){
    this->S0 = S0;
    this->S1 = S1;
    this->S2 = S2;
    this->S3 = S3;
    this->SIG = SIG;
    this->pcf = pcf;
    this->connected = false;
}

bool CD74HC4067MODULE::begin(){
    if(!this->pcf || !this->pcf->isConnected()){
        this->connected = false;
        return false;
    }

    this->connected = true;
    return this->connected;
}

bool CD74HC4067MODULE::reconnect(){
    if(!this->pcf || !this->pcf->isConnected()){
        this->connected = false;
        return false;
    }

    this->connected = true;
    return this->connected;
}


int CD74HC4067MODULE::read(uint8_t pin) {
    if (!this->pcf || pin > 15) return -1;

    bool ok = true;
    ok &= this->pcf->write(this->S0, pin & 1);
    ok &= this->pcf->write(this->S1, (pin >> 1) & 1);
    ok &= this->pcf->write(this->S2, (pin >> 2) & 1);
    ok &= this->pcf->write(this->S3, (pin >> 3) & 1);

    if (!ok) return -1;

    delayMicroseconds(50);
    return analogRead(this->SIG);
}

bool CD74HC4067MODULE::isConnected(){
    return this->connected;
}