#ifndef CONFIG_THRESHOLD_H
#define CONFIG_THRESHOLD_H

// ================= TIMING =================
#define SENSOR_INTERVAL       1000UL
#define DEVICE_INTERVAL       50UL
#define RECONNECT_INTERVAL    3000UL
#define MQTTPUBLISH_INTERVAL  2000UL
#define CURTAIN_MIN_HOLD      10000UL
#define WINDOW_RAIN_DURATION  1500UL
#define WINDOW_DURATION       3000UL
#define BOOT_DELAY_MS         60000UL   // Đợi 1 phút sau khi boot trước khi auto

// ================= SOIL =================
// ADC cao = đất khô; ADC thấp = đất ướt
#define SOIL_DRY_RAW 1000      // ADC khô (max lý thuyết)
#define SOIL_WET_RAW 300       // ADC ướt (min lý thuyết)

// Ngưỡng bơm (% độ ẩm — thấp = khô, cao = ướt)
#define SOIL_DRY_PERCENT 40.0   // ≤ 40% (raw ≥ 720) → BẬT bơm
#define SOIL_WET_PERCENT 60.0  
// ================= WATER =================
#define WATER_EMPTY_RAW 100
#define WATER_FULL_RAW  600

#define WATER_STORAGE_START 10
#define WATER_STORAGE_STOP  30

#define WATER_RAIN_MAXIMUM  90.0

// ================= ENVIRONMENT =================
#define FAN_TEMP_ON  29.0
#define FAN_TEMP_OFF 27.0

#define FAN_HUMIDITY_ON  80.0
#define FAN_HUMIDITY_OFF 70.0

#define MIST_HUMIDITY_ON  68.0
#define MIST_HUMIDITY_OFF 75.0

// ================= LED =================
// Bật LED khi lux trung bình (5h-21h) < LOW
// Tắt LED khi lux trung bình > HIGH
// Hysteresis để tránh bật/tắt liên tục
#define LED_AVG_LUX_LOW   5000.0
#define LED_AVG_LUX_HIGH  10000.0
#define DAILY_LIGHT_TARGET_LUX_HOURS 220000.0

// Khung giờ LED hoạt động (5h sáng → 21h tối)
#define LED_START_HOUR 5
#define LED_STOP_HOUR 21

// ================= VENTILATION =================
#define OUTSIDE_HUMIDITY_LIMIT 80.0

// ================= CURTAIN =================
// Rèm chỉ dựa vào ánh sáng, không dùng nhiệt độ
#define CURTAIN_LIGHT_CLOSE  5000.0
#define CURTAIN_LIGHT_OPEN   2000.0

// ================= RAIN_THRESHOLD =================
#define RAIN_THRESHOLD 400

// Motor_1 config
#define MOTOR_1_THRESHOLD_FORWARD 1950
#define MOTOR_1_THRESHOLD_BACKWARD 1550
#define MOTOR_1_PWM 450

// Motor_2 config
#define MOTOR_2_THRESHOLD_FORWARD 2250
#define MOTOR_2_THRESHOLD_BACKWARD 1670
#define MOTOR_2_PWM 450

// Motor_3 config - USING PCF_2
#define MOTOR_3_THRESHOLD_FORWARD 1920
#define MOTOR_3_THRESHOLD_BACKWARD 1600
#define MOTOR_3_PWM 450

// Window_rain config
#define WINDOW_RAIN_START_ANGLE 0
#define WINDOW_RAIN_END_ANGLE 90

// Window_left config
#define WINDOW_LEFT_START_ANGLE 180
#define WINDOW_LEFT_END_ANGLE 20

// Window_right config
#define WINDOW_RIGHT_START_ANGLE 0
#define WINDOW_RIGHT_END_ANGLE 160

#endif