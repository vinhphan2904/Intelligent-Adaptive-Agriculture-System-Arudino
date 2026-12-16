#include <Modules/esp_function.h>


bool ESP8266MODULE::scan_address(){
    uint8_t cnt = 0;
    for(uint8_t address = 1;address < 128;address++){
        Wire.beginTransmission(address);
        uint8_t err = Wire.endTransmission();
        if(err == 0){
            Serial.printf("Found device at address 0x%02X \n",address);
            cnt++;
        }
    }
    if(cnt == 0){
        return false;
    }
    return true;
}