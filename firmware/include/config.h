#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>
#include <stdint.h>

typedef struct{
    bool I2CNonop;
    bool OLED1Nonop;
    bool OLED2Nonop;
    bool QRENonop;
    bool ENC1Nonop;
    bool ENC2Nonop;
    bool ENC3Nonop;
    bool ENC4Nonop;
    bool FUELNonop;
    float FUEL_VOLTS;
    float FUEL_PCT;
    float FUEL_TEMP;
} widget_t;
extern widget_t IAS9000;

#define HW_INIT_RETRIES 3
#define CONTROL_LOOP_INTERVAL 0
#define DISPLAY_REFRESH_INTERVAL 300

#define EKF_N 1   // state variables — airspeed
#define EKF_M 3   // measurements — three pitot sensors

#define AIRSPEED_MAX 600

#endif