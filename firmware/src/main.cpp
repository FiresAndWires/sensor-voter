#include <Arduino.h>
#include "config.h"
#include "core/voter_det.h"
#include "core/voter_prob.h"
#include "core/controls.h"
#include "core/display.h"
#include "core/fuelgauge.h"

//PROTOTYPES
static void modeHWInfo();
static void modeReset();
static void modeSimSettings();
static void modeSim();

//HARDWARE STATUS STRUCT
widget_t IAS9000;

enum Mode{
    MODE_RESET,
    MODE_HWINFO, 
    MODE_SETTINGS,
    MODE_SIM
};
static uint8_t control_button_pressed_last;
static uint32_t control_loop_timestamp_last;
static uint32_t display_referesh_timestamp_last;

static enum Mode mode = MODE_HWINFO;

static const float VP_INIT_AIRSPEED = 0;
static const float VP_INIT_COVARIANCE = 1.0;

void setup() {
    IAS9000.I2CNonop = true;
    IAS9000.OLED1Nonop = true;
    IAS9000.OLED2Nonop = true;
    IAS9000.QRENonop = true;
    IAS9000.ENC1Nonop = true;
    IAS9000.ENC2Nonop = true;
    IAS9000.ENC3Nonop = true;
    IAS9000.ENC4Nonop = true;
    IAS9000.FUELNonop = true;
    IAS9000.FUEL_VOLTS = 0.0F;
    IAS9000.FUEL_PCT = 0.0F;
    IAS9000.FUEL_TEMP = 0.0F;

    Serial.begin(115200);
    while (!Serial && millis() < 5000) {
        delay(10);
    }
    Serial.print("main.setup()");

    // 1. Fire up the hardware I2C bus
    Wire.begin(); // Fallback if the variant maps them natively
    IAS9000.I2CNonop = false;
    delay(2000);
for (uint8_t addr = 1; addr < 127; addr++) {
  Wire.beginTransmission(addr);
  if (Wire.endTransmission() == 0) {
    Serial.print("I2C found: 0x");
    Serial.println(addr, HEX);
  }
}


    // 2. Fire up the two OLEDs    
    display_init();
    Serial.println("main.cpp: init() - display_init() complete");
    display_hwinfo();

    // 3. Fire up the control board
    controls_init();
    Serial.println("main.cpp: init() - controls_init() complete");
    display_hwinfo();

    // 4. Fire up the fuel gauge
    fuelgauge_init();
    Serial.println("main.cpp: init() - fuelgauge_init() complete");
    display_hwinfo();

    // 4. Initialize the algorithm
    vp_init(VP_INIT_AIRSPEED, VP_INIT_COVARIANCE);    
}

void loop() {                                                                  
    uint32_t timestamp = millis();
    if (timestamp - control_loop_timestamp_last > CONTROL_LOOP_INTERVAL){
        //fetch value from physical controls
        Serial.println("main.cpp | loop() | controls_read()");
        control_loop_timestamp_last = millis();
        
        uint8_t btnPressed = controls_read();
        if (btnPressed == 0){
            control_button_pressed_last = 0;
        } else if (btnPressed != control_button_pressed_last){
            control_button_pressed_last = btnPressed;
            
            switch(btnPressed){
                case PIN_PITOT_1: //12
                    if (mode == MODE_SETTINGS){
                        mode = MODE_HWINFO;
                    }
                    break;        
                case PIN_PITOT_2: //14
                    if (mode == MODE_SETTINGS){
                        mode = MODE_SIM;
                    }else if (mode == MODE_HWINFO){
                        mode = MODE_SETTINGS;
                    }
                    break;
                case PIN_PITOT_3: //17
                    if (mode == MODE_SETTINGS || mode == MODE_HWINFO){
                        mode = MODE_RESET;
                    }
                    break;
                case PIN_THROTTLE: //9
                    if (mode == MODE_SIM){
                        mode = MODE_SETTINGS;
                    } 
                    break;
                default:
                    break;
            }
        }
    }

    Serial.print("- - - MODE: "); Serial.print(mode); Serial.println("");
    switch (mode){
        case MODE_SIM: {
            modeSim();
            uint32_t timestamp = millis();
            if (timestamp - display_referesh_timestamp_last > DISPLAY_REFRESH_INTERVAL){
                display_simupdate(&gaugeDet);
                display_simupdate(&gaugeProb);   
                display_referesh_timestamp_last = millis();
            }
            break;
        }
        case MODE_SETTINGS:
            modeSimSettings();
            break;
        case MODE_HWINFO:
            fuelgauge_read(&IAS9000);
            modeHWInfo();
            break;
        case MODE_RESET:
            modeReset();
            break;
        default:
            break;
    }
}

static void modeSim(){
    
    // deterministic airspeed calc
    Serial.print("Airspeed (det): ");
    float airspeed_deterministic = vd_calcAS((float)control[1].pitotIAS, (float)control[2].pitotIAS, (float)control[3].pitotIAS);
    gaugeDet.airspeed = airspeed_deterministic;
    Serial.println(airspeed_deterministic);

    // probabalistic airspeed calc
        //interpret range
    uint16_t tmpRangeMax = control[1].pitotIAS > control[2].pitotIAS ? control[1].pitotIAS : control[2].pitotIAS;
    tmpRangeMax = control[3].pitotIAS > tmpRangeMax ? control[3].pitotIAS : tmpRangeMax;
    uint16_t tmpRangeMin = control[1].pitotIAS < control[2].pitotIAS ? control[1].pitotIAS : control[2].pitotIAS;
    tmpRangeMin = control[3].pitotIAS < tmpRangeMin ? control[3].pitotIAS : tmpRangeMin;
    uint16_t tmpRange = (uint16_t) (tmpRangeMax - tmpRangeMin);
        //IAS
    airspeed_probablistic_t tmp_airspeed_probablistic = vp_calcAS((float)control[1].pitotIAS, (float)control[2].pitotIAS, (float)control[3].pitotIAS);
    gaugeProb.airspeed = tmp_airspeed_probablistic.airspeed;
    gaugeProb.variance = (float) tmpRange;
    Serial.print("Airspeed (prob): ");
        Serial.println(tmp_airspeed_probablistic.airspeed);
    Serial.print("Confidence (prob): ");
        Serial.println(tmp_airspeed_probablistic.confidence);
    Serial.print("Variance Range (kts): ");
        Serial.println(tmpRange);         
}

static void modeSimSettings(){
    display_simsettings(control[0].throttleValue, control[1].pitotBlockagePct, control[2].pitotBlockagePct, control[3].pitotBlockagePct);
}

static void modeHWInfo(){
    display_hwinfo();
}

static void modeReset(){
    controls_reset();
    display_reset();
}