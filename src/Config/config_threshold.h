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
// ================= SOIL =================

// Giả định ADC cao = đất khô.
// Bạn sẽ hiệu chỉnh lại sau.
#define SOIL_DRY_THRESHOLD 650
#define SOIL_WET_THRESHOLD 550

// ================= WATER =================

// Giá trị tạm thời, cần hiệu chỉnh theo cảm biến.
#define WATER_EMPTY_RAW 100
#define WATER_FULL_RAW  600

#define WATER_STORAGE_START 10
#define WATER_STORAGE_STOP  30

#define WATER_RAIN_MAXIMUM  90.0

// ================= ENVIRONMENT =================

#define FAN_TEMP_ON  24.0
#define FAN_TEMP_OFF 22.0

#define FAN_HUMIDITY_ON  80.0
#define FAN_HUMIDITY_OFF 70.0


#define MIST_HUMIDITY_ON  65.0
#define MIST_HUMIDITY_OFF 75.0


#define LED_LUX_ON  500.0
#define LED_LUX_OFF 600.0

// Mục tiêu thử nghiệm ban đầu, cần hiệu chỉnh theo thực nghiệm
#define DAILY_LIGHT_TARGET_LUX_HOURS 220000.0

// Giờ kết thúc bổ sung ánh sáng
#define LED_START_HOUR 17
#define LED_STOP_HOUR 21
// ================= VENTILATION =================

#define OUTSIDE_HUMIDITY_LIMIT 80.0

// ================= CURTAIN =================

#define CURTAIN_LIGHT_CLOSE  5000.0
#define CURTAIN_LIGHT_OPEN   2000.0

#define CURTAIN_TEMP_CLOSE 25.0
#define CURTAIN_TEMP_OPEN  23.0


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