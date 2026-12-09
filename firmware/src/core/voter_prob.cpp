#include "voter_prob.h"
#include <tinyekf.h>

// create local EKF instance
static ekf_t vpEKF;

void vp_init(float vp_init_airspeed, float vp_init_covariance){
    // create intialization vector
    float myCovarianceSeedVector[1] = {vp_init_covariance};

    // call tinyEKF intialization
    ekf_initialize(&vpEKF, myCovarianceSeedVector);

    // set initial estimated airspeed
    vpEKF.x[0] = vp_init_airspeed;
}

airspeed_probablistic_t vp_calcAS(float p1, float p2, float p3){
    float tmpFX[EKF_N] = {vpEKF.x[0]};
    float tmpF[1] = {1.0f};
    float tmpQ[1] = {0.1f};
    ekf_predict(&vpEKF, tmpFX, tmpF, tmpQ);

    //sensor readings
    float z[EKF_M] = {p1, p2, p3};
    //current airspeed estimate
    float hx[EKF_M] = {vpEKF.x[0], vpEKF.x[0], vpEKF.x[0]};
    //sensor reading scaling coefficient
    float H[EKF_N * EKF_M] = {1.0f, 1.0f, 1.0f};
    //sensor noise trust factor (small R = trusty sensor)
    float R[EKF_M * EKF_M] = {
        1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f
    };

    //returns a boolean - always true - so ignore it:
    ekf_update(&vpEKF, z, hx, H, R);

    airspeed_probablistic_t airspeed_probablistic;
    airspeed_probablistic.airspeed = vpEKF.x[0];
    airspeed_probablistic.confidence = vpEKF.P[0];
    airspeed_probablistic.variance = fmaxf(fmaxf(p1, p2), p3) - fminf(fminf(p1, p2), p3);

    return (airspeed_probablistic);

}