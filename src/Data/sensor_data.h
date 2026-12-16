#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>
struct SensorData {
    // Temperature and humidity
    int temperature_inside = 0;
    int humidity_inside = 0;

    int temperature_outside = 0;
    int humidity_outside = 0;

    // Light
    int light_lux = 0;

    // Soil moisture
    int soil_1 = 0;
    int soil_2 = 0;
    int soil_3 = 0;
    int soil_average = 0;

    // Water level
    int water_raw = 0;
    int water_percent = 0;

    // Rain
    int rain_raw = 0;
    bool raining = false;

    friend Print& operator << (Print& out,const SensorData& x){
        out.println("===== SENSOR DATA =====");

        out.print("Temperature inside: ");
        out.println(x.temperature_inside);

        out.print("Humidity inside: ");
        out.println(x.humidity_inside);

        out.print("Temperature outside: ");
        out.println(x.temperature_outside);

        out.print("Humidity outside: ");
        out.println(x.humidity_outside);

        out.print("Light: ");
        out.println(x.light_lux);

        out.print("Soil 1: ");
        out.println(x.soil_1);

        out.print("Soil 2: ");
        out.println(x.soil_2);

        out.print("Soil 3: ");
        out.println(x.soil_3);

        out.print("Soil average: ");
        out.println(x.soil_average);

        out.print("Water raw: ");
        out.println(x.water_raw);

        out.print("Water percent: ");
        out.println(x.water_percent);

        out.print("Rain raw: ");
        out.println(x.rain_raw);

        out.print("Raining: ");
        out.println(x.raining ? "Yes" : "No");

        out.println("=======================");

        return out;
    }
};


#endif