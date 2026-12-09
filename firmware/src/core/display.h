#ifndef DISPLAY_H
#define DISPLAY_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

typedef struct {
    Adafruit_SSD1306 *device;
    float airspeed;
    float airspeed_prev;
    float variance;
} gauge_t;

extern gauge_t gaugeDet;
extern gauge_t gaugeProb;
extern void display_init();
extern void display_hwinfo();
extern void display_reset();
extern void display_simsettings(uint16_t, uint16_t, uint16_t, uint16_t);
extern void display_simupdate(gauge_t*);

#endif