#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>
#include <math.h>

struct SensorData {
    float temperature_inside = NAN;
    float humidity_inside = NAN;

    float temperature_outside = NAN;
    float humidity_outside = NAN;

    float light_lux = NAN;

    int soil_1 = -1;
    int soil_2 = -1;
    int soil_3 = -1;
    float soil_average = NAN;   // raw ADC trung bình
    float soil_percent = NAN;   // 0-100% (đã map)

    int water_raw = -1;
    float water_percent = NAN;

    int rain_raw = -1;
    bool raining = false;

    friend Print& operator << (Print& out,const SensorData& x){
        out.println("===== SENSOR DATA =====");
        out.print("Temperature inside: "); out.println(x.temperature_inside);
        out.print("Humidity inside: "); out.println(x.humidity_inside);
        out.print("Temperature outside: "); out.println(x.temperature_outside);
        out.print("Humidity outside: "); out.println(x.humidity_outside);
        out.print("Light: "); out.println(x.light_lux);
        out.print("Soil 1: "); out.println(x.soil_1);
        out.print("Soil 2: "); out.println(x.soil_2);
        out.print("Soil 3: "); out.println(x.soil_3);
        out.print("Soil average: "); out.println(x.soil_average);
        out.print("Soil percent: "); out.println(x.soil_percent);
        out.print("Water raw: "); out.println(x.water_raw);
        out.print("Water percent: "); out.println(x.water_percent);
        out.print("Rain raw: "); out.println(x.rain_raw);
        out.print("Raining: "); out.println(x.raining ? "Yes" : "No");
        out.println("=======================");
        return out;
    }
};

#endif