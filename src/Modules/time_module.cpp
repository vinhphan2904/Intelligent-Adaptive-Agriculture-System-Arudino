#include "Modules/time_module.h"

bool TIMEMODULE::begin(){
    configTime(
        7 * 3600,
        0,
        "pool.ntp.org"
    );

    return true;
}

bool TIMEMODULE::update(){
    time_t now = time(nullptr);

    if(now > 1700000000) this->synced = true;

    return this->synced;
}


time_t TIMEMODULE::getTimestamp(){
    if(!this->synced) return 0;

    return time(nullptr);
}

bool TIMEMODULE::getTime(tm &timeInfo){
    if(!this->synced) return false;

    time_t now = time(nullptr);

    localtime_r(&now,&timeInfo);

    return true;
}


