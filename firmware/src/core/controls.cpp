#include "config.h"
#include <Adafruit_seesaw.h>
#include "controls.h"

static Adafruit_seesaw controlboard = Adafruit_seesaw(&Wire);

control_t control[CONTROLS_COUNT];

void controls_init(){   
    Serial.println("controls.controls_init()");    
    for (uint8_t retryCtr = 1; retryCtr <= HW_INIT_RETRIES; retryCtr++){
        if (controlboard.begin(0x49)){
            // success
            IAS9000.QRENonop = false;
            break;
        } else {
            delay(100);
        }
    }
    if (IAS9000.QRENonop){
        Serial.println("controls.controls_init(): FAILED");    
    } else {
        controlboard.pinMode(PIN_PITOT_1, INPUT_PULLUP);
        IAS9000.ENC1Nonop = false;
        controlboard.pinMode(PIN_PITOT_2, INPUT_PULLUP);
        IAS9000.ENC2Nonop = false;
        controlboard.pinMode(PIN_PITOT_3, INPUT_PULLUP);
        IAS9000.ENC3Nonop = false;
        controlboard.pinMode(PIN_THROTTLE, INPUT_PULLUP);
        IAS9000.ENC4Nonop = false;
        controls_reset();
    }
}

void controls_reset(){
    //init control structs
    Serial.println("controls.controls_reset()");    
    for (uint8_t ctr = 0; ctr < CONTROLS_COUNT; ctr++){
        control[ctr].controlRawPositionLast = controlboard.getEncoderPosition(ctr);
        control[ctr].pitotBlockagePct = 0;
        control[ctr].pitotIAS = 0;
        control[ctr].throttleValue = 0;
    }
}

uint8_t controls_read(){
    Serial.println("controls.controls_read()");    
    for (uint8_t ctr = 0; ctr < CONTROLS_COUNT; ctr++){
        int32_t tmpDelta = controlboard.getEncoderPosition(ctr) - control[ctr].controlRawPositionLast;
        Serial.print("  delta("); Serial.print(ctr); Serial.print("): "); Serial.println(tmpDelta);
        control[ctr].controlRawPositionLast += tmpDelta; 
        int32_t tmpControlValue = 0; 
        switch (ctr){
            case 0:
                //throttle    
                tmpControlValue = control[ctr].throttleValue + (tmpDelta * 6);
                tmpControlValue = tmpControlValue <   0 ?   0 : tmpControlValue;
                tmpControlValue = tmpControlValue > AIRSPEED_MAX ? AIRSPEED_MAX : tmpControlValue;
                //Serial.print("    throttle("); Serial.print(ctr); Serial.print("): "); Serial.println(tmpControlValue);
                control[ctr].throttleValue = (uint16_t) tmpControlValue;
                break;
            default:
                tmpControlValue = control[ctr].pitotBlockagePct + tmpDelta;
                tmpControlValue = tmpControlValue <   0 ?   0 : tmpControlValue;
                tmpControlValue = tmpControlValue > 100 ? 100 : tmpControlValue;
                //Serial.print("    block pct("); Serial.print(ctr); Serial.print("): "); Serial.println(tmpControlValue);
                control[ctr].pitotBlockagePct = (uint16_t) tmpControlValue;
                control[ctr].pitotIAS = (uint16_t) ((100 - tmpControlValue) * control[0].throttleValue / 100);
                break;
        }
    }

    // BUTTON PUSHED?
    uint8_t tmpReturnControlIndex = 0;
    if (!controlboard.digitalRead(PIN_PITOT_1)) { 
        tmpReturnControlIndex = (uint8_t) PIN_PITOT_1;
    } else if (!controlboard.digitalRead(PIN_PITOT_2)) {
        tmpReturnControlIndex = (uint8_t) PIN_PITOT_2;
    } else if (!controlboard.digitalRead(PIN_PITOT_3)) {
        tmpReturnControlIndex = (uint8_t) PIN_PITOT_3;
    } else if (!controlboard.digitalRead(PIN_THROTTLE)) { 
        tmpReturnControlIndex = (uint8_t) PIN_THROTTLE;
    }
    if (tmpReturnControlIndex != 0){
        Serial.print("tmpReturnControl: ");Serial.println(tmpReturnControlIndex);
    }
    return tmpReturnControlIndex;
}