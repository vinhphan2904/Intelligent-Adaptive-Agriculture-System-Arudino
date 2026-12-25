#include "Modules/dht11.h"

DHTMODULE::DHTMODULE(uint8_t DHT_PIN,uint8_t DHT_TYPE):dht(DHT_PIN,DHT_TYPE){
    this->DHT_PIN = DHT_PIN;
    this->DHT_TYPE = DHT_TYPE;
    this->connected = false;
}

bool DHTMODULE::begin(){
    this->dht.begin();

    delay(2000);

    float temperature = this->dht.readTemperature();
    float humidity = this->dht.readHumidity();

    this->connected = !isnan(temperature) && !isnan(humidity);

    return this->connected;
}

bool DHTMODULE::reconnect(){
    this->connected = false;

    this->dht.begin();

    delay(2000);

    float temperature = this->dht.readTemperature();
    float humidity = this->dht.readHumidity();

    if(isnan(temperature) || isnan(humidity)){
        return false;
    }

    this->connected = true;

    return true;
}

float DHTMODULE::readTemperature(){
    if(!this->connected) return NAN;

    float temperature = this->dht.readTemperature();
    if(isnan(temperature)){
        this->connected = false;
        return NAN;
    }
    return temperature;
}

float DHTMODULE::readHumidity(){
    if(!this->connected) return NAN;

    float humidity = this->dht.readHumidity();

    if(isnan(humidity)){
        this->connected = false;
        return NAN;
    }
    return humidity;
}

bool DHTMODULE::isConnected(){
    return this->connected;
}