#include "voter_det.h"

float vd_calcAS (float p1, float p2, float p3){
 if (p1 > p2){
    float tmp = p1; p1 = p2; p2 = tmp;
 }
 if (p2 > p3){
    float tmp = p2; p2 = p3; p3 = tmp;
 }   
 if (p1 > p2){
    float tmp = p1; p1 = p2; p2 = tmp;
 }
 return p2;
}