#ifndef DEVICE_STATUS_H
#define DEVICE_STATUS_H


struct DeviceStatus {
    bool pump_rain = false;
    bool pump_storage = false;

    bool fan = false;
    bool led = false;
    bool mist = false;

    // Cửa thu nước mưa
    bool window_rain = false;
    bool window_rain_status = false;

    // Cửa thông gió
    bool window_left = false;
    bool window_right = false;
    bool window_status = false;

    // Rèm: true = mở, false = đóng
    bool curtain_target = false;
    bool curtain_status = false;
};

#endif