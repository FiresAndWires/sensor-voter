#ifndef CONTROLS_H
#define CONTROLS_H

#define CONTROLS_COUNT 4
#define CONTROLS_PITOT_COUNT 3

#define PIN_PITOT_1 14
#define PIN_PITOT_2 17
#define PIN_PITOT_3 9
#define PIN_THROTTLE 12

extern void controls_init();
extern void controls_reset();
extern uint8_t controls_read();


typedef struct{
    int32_t controlRawPositionLast;
    uint16_t throttleValue;
    uint16_t pitotBlockagePct;
    uint16_t pitotIAS;
}control_t;

extern control_t control[CONTROLS_COUNT];

#endif