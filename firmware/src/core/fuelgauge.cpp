#include "config.h"
#include <Adafruit_LC709203F.h>
#include "fuelgauge.h"

static Adafruit_LC709203F fuelgauge  = Adafruit_LC709203F();

void fuelgauge_init(){
    Serial.println("fuelgauge.fuelgauge_init()");    
    for (uint8_t retryCtr = 1; retryCtr <= HW_INIT_RETRIES; retryCtr++){
        if (fuelgauge.begin()){
            // success
            IAS9000.FUELNonop = false;
            break;
        } else {
            delay(100);
        }
    }
    if (IAS9000.FUELNonop){
        Serial.println("controls.fuelgauge_init(): FAILED");    
    } else {
        // set pack size
        fuelgauge.setPackSize(LC709203F_APA_200MAH);
        // rate
        fuelgauge.setAlarmVoltage(3.4);
    }
}

void fuelgauge_read(widget_t *passedInWidget){
    Serial.println("fuelgauge.fuelgauge_read()");
    if (!passedInWidget->FUELNonop){
        /* IC version reads back 0 when the I2C read or CRC check fails */
        if (fuelgauge.getICversion() == 0U){
            Serial.println("fuelgauge.fuelgauge_read(): read FAILED");
            passedInWidget->FUELNonop = true;
        } else {
            passedInWidget->FUEL_VOLTS = fuelgauge.cellVoltage();
            passedInWidget->FUEL_PCT = fuelgauge.cellPercent();
            passedInWidget->FUEL_TEMP = fuelgauge.getCellTemperature();
        }
    }
}