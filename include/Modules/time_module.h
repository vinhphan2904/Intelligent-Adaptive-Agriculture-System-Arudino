#ifndef TIME_MANAGER_H
#define TIME_MANAGER_H

#include <time.h>
#include <Arduino.h>

class TIMEMODULE{
    private:
        bool synced = false;
    public:
        bool begin();
        bool update();
        time_t getTimestamp();
        bool getTime(tm &timeInfo);
};


#endif