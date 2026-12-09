#ifndef VOTER_PROB_H
#define VOTER_PROB_H

#include "config.h"

typedef struct {
    float airspeed;
    float confidence;
    float variance;
} airspeed_probablistic_t;

extern void vp_init(float vp_init_airspeed, float vp_init_covariance);
extern airspeed_probablistic_t vp_calcAS(float p1, float p2, float p3);

#endif