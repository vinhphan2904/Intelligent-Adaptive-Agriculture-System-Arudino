#include "Modules/pca9685.h"
#include "Modules/tca9548a.h"


PCA9685MODULE::PCA9685MODULE(uint8_t addr,uint8_t tca_channel,uint16_t freq,TCA9548AMODULE* tca):pca(addr){
    this->address = addr;
    this->frequency = freq;
    this->channel_tca = tca_channel;
    this->connected = false;
    this->tca = tca;
};

bool PCA9685MODULE::begin(){
    if(!this->tca->select_channel(this->channel_tca)) return false;
    bool connected = this->pca.begin();

    if(!connected){
        this->connected = false;
        return false;

    }
    this->pca.setPWMFreq(this->frequency);
    this->connected = true;
    return true;

}

bool PCA9685MODULE::reconnect(){
    if(!this->tca->select_channel(this->channel_tca)) return false;
    bool connected = this->pca.begin();

    if(!connected){
        this->connected = false;
        return false;

    }
    this->pca.setPWMFreq(this->frequency);
    this->connected = true;
    return true;

}

void PCA9685MODULE::setPWM(uint8_t pwm_channel,uint8_t angle){
    if(!this->connected) return;
    if(!this->tca->select_channel(this->channel_tca)) return;
    if(pwm_channel > 15) return;
    angle = constrain(angle,0,180);
    uint16_t pulse = map(angle,0,180,120,490);
    this->pca.setPWM(pwm_channel,0,pulse);
}

void PCA9685MODULE::open(uint8_t pwm_channel,uint8_t start_angle,uint8_t end_angle){
    if(!this->connected) return;
    if(!this->tca->select_channel(this->channel_tca)) return;    
    if(pwm_channel > 15) return;
    start_angle = constrain(start_angle,0,180);
    end_angle = constrain(end_angle,0,180);
    uint16_t start_pulse = map(start_angle,0,180,120,490);
    uint16_t end_pulse = map(end_angle,0,180,120,490);
    if(start_pulse < end_pulse){
        for(int pulse = start_pulse;pulse <= end_pulse;pulse += 5){
            this->pca.setPWM(pwm_channel,0,pulse);
            delay(10);
            yield();
        }
    }
    else{
        for(int pulse = start_pulse;pulse >= end_pulse;pulse -= 5){
            this->pca.setPWM(pwm_channel,0,pulse);
            delay(10);
            yield();
        }        
    }
}

void PCA9685MODULE::close(uint8_t pwm_channel,uint8_t start_angle,uint8_t end_angle){
    if(!this->connected) return;
    if(!this->tca->select_channel(this->channel_tca)) return;
    
    if(pwm_channel > 15) return;
    start_angle = constrain(start_angle,0,180);
    end_angle = constrain(end_angle,0,180);
    uint16_t start_pulse = map(start_angle,0,180,120,490);
    uint16_t end_pulse = map(end_angle,0,180,120,490);
    if(start_pulse < end_pulse){
        for(int pulse = end_pulse;pulse >= start_pulse;pulse -= 5){
            this->pca.setPWM(pwm_channel,0,pulse);
            delay(10);
            yield();
        }
    }
    else{
        for(int pulse = end_pulse;pulse <= start_pulse;pulse += 5){
            this->pca.setPWM(pwm_channel,0,pulse);
            delay(10);
            yield();
        }        
    }
}


bool PCA9685MODULE::isConnected(){
    return this->connected;
}