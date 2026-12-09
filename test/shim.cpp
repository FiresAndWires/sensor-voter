#include "../firmware/src/core/voter_det.h"

extern "C" float shim_vd_calcAS(float p1, float p2, float p3){

    return vd_calcAS(p1, p2, p3);

}

