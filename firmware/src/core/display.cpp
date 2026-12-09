#include "config.h"
#include "math.h"
#include "display.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
static Adafruit_SSD1306 display1(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
static Adafruit_SSD1306 display2(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
gauge_t gaugeDet;
gauge_t gaugeProb;

#define TAPE_MARGIN_LEFT 10
#define TAPE_WIDTH 32
#define TAPE_ZERO_OFFSET 50
#define TAPE_TICK_MAJOR_WIDTH 8
#define TAPE_TICK_MINOR_WIDTH 5
#define TAPE_SCALE 20

//PROTOTYPES
void display_init();    //extern
void display_hwinfo();    //extern
void display_reset();   //extern
void display_simsettings(uint16_t, uint16_t, uint16_t, uint16_t);//extern
void display_simupdate(gauge_t *passedInGauge);
static void display_resetRuntimeValues();

//ROUTINES
void display_init(){
    Serial.println("display.display_init()");    

    //GAUGE DET
    gaugeDet.device = &display1;
    for (uint8_t retryCtr = 1; retryCtr <= HW_INIT_RETRIES; retryCtr++){
        if (display1.begin(SSD1306_SWITCHCAPVCC, 0x3C)){
            // success
            IAS9000.OLED1Nonop = false;
            break;
        } else {
            delay(100);
        }
    }
    if (IAS9000.OLED1Nonop){
        Serial.println("OLED 1 failed");        
    } else {
        display1.setRotation(3);
        display1.clearDisplay();
        display1.setTextSize(1);
        display1.setTextColor(SSD1306_WHITE);
        display1.display();
    }

    //GAUGE PROB
    gaugeProb.device = &display2;
       for (uint8_t retryCtr = 1; retryCtr <= HW_INIT_RETRIES; retryCtr++){
         if (display2.begin(SSD1306_SWITCHCAPVCC, 0x3D)){
            // success
            IAS9000.OLED2Nonop = false;
            break;
        } else {
            delay(100);
        }
    }
    if (IAS9000.OLED2Nonop){  
        Serial.println("OLED 2 failed");
    } else {
        display2.setRotation(3);
        display2.clearDisplay();
        display2.setTextSize(1);
        display2.setTextColor(SSD1306_WHITE);
        display2.display();
    }

    //INIT RUNTIME VALUES
    display_resetRuntimeValues();

}

void display_hwinfo(){
    Serial.println("display.display_info()");    
    display2.setRotation(1);
    display1.clearDisplay();
    display1.setCursor(0, 0);
    display1.println("  IAS Sim");
    display1.println("Det vs Prb");
    display1.println("----------");
    display1.println("HW STATUS");
    display1.println("I2C:  ");
    display1.print("OLED1:"); (!IAS9000.OLED1Nonop) ? display1.write(0x09) : display1.write(0x58);display1.println("");
    display1.print("OLED2:"); (!IAS9000.OLED2Nonop) ? display1.write(0x09) : display1.write(0x58);display1.println("");
    display1.print("QRE:  "); (!IAS9000.QRENonop)   ? display1.write(0x09) : display1.write(0x58);display1.println("");
    display1.print("ENC1: "); (!IAS9000.ENC1Nonop)  ? display1.write(0x09) : display1.write(0x58);display1.println("");
    display1.print("ENC2: "); (!IAS9000.ENC2Nonop)  ? display1.write(0x09) : display1.write(0x58);display1.println("");
    display1.print("ENC3: "); (!IAS9000.ENC3Nonop)  ? display1.write(0x09) : display1.write(0x58);display1.println("");
    display1.print("ENC4: "); (!IAS9000.ENC4Nonop)  ? display1.write(0x09) : display1.write(0x58);display1.println("");
    display1.print("FUEL: "); (!IAS9000.FUELNonop)  ? display1.write(0x09) : display1.write(0x58);display1.println("");
    display1.println("");
    display1.println("P2: back");
    display1.println("P3: reset");
    display1.display();

    display2.clearDisplay();
    display2.setCursor(0, 0);
    display2.println("  IAS Sim");
    display2.println("Det vs Prb");
    display2.println("----------");
    display2.println("BATT STAT");
    display2.println("");
    display2.print("V: "); (IAS9000.FUELNonop) ? display2.println("---") :  display2.println(IAS9000.FUEL_VOLTS, 2);
    display2.print("%: "); (IAS9000.FUELNonop) ? display2.println("---") :  display2.println(IAS9000.FUEL_PCT, 0);
    display2.print("T: "); (IAS9000.FUELNonop) ? display2.println("---") :  display2.println(IAS9000.FUEL_TEMP, 1);
    display2.display();
}

void display_reset(){
    Serial.println("display.display_reset()");    
    display_resetRuntimeValues();
}

void display_simsettings(uint16_t tmpThrottle, uint16_t tmpP1pct, uint16_t tmpP2pct, uint16_t tmpP3pct){
    Serial.println("display.display_settings()");    
    display1.clearDisplay();
    display1.setCursor(0, 0);
    display1.print("THR:");
        display1.print(tmpThrottle);
        display1.println("kts");
    display1.print("P1 : ");
        display1.print(tmpP1pct);
        display1.println("%");
    display1.print("P2 : ");
        display1.print(tmpP2pct);
        display1.println("%");
    display1.print("P3 : ");
        display1.print(tmpP3pct);
        display1.println("%");
    display1.println("");
    display1.println("P2: back");
    display1.println("P3: reset");
    display1.display();

    display2.clearDisplay();
    display2.setCursor(0, 0);
    display2.println("  IAS Sim");
    display2.println("Det vs Prb");
    display2.println("----------");
    display2.println("BATT STAT");
    display2.println("");
    display2.print("V: "); (IAS9000.FUELNonop) ? display2.println("---") : display2.println(IAS9000.FUEL_VOLTS, 2);
    display2.print("%: "); (IAS9000.FUELNonop) ? display2.println("---") : display2.println(IAS9000.FUEL_PCT, 0);
    display2.print("T: "); (IAS9000.FUELNonop) ? display2.println("---") : display2.println(IAS9000.FUEL_TEMP, 1);
    display2.display();
}

static void display_resetRuntimeValues(){
    Serial.println("display.display_resetRuntimeValues()");    
    gaugeDet.airspeed = 0.0f;
    gaugeDet.airspeed_prev = 0.0f;
    gaugeProb.airspeed = 0.0f;
    gaugeProb.airspeed_prev = 0.0f;
}

void display_simupdate(gauge_t *passedInGauge){
    Serial.println("display.display_simupdate()");    
    if (((passedInGauge->device == &display1) && (!IAS9000.OLED1Nonop)) || ((passedInGauge->device == &display2) && (!IAS9000.OLED2Nonop))){
        // only draw if target display is operational
        passedInGauge->device->clearDisplay();

        passedInGauge->airspeed_prev = passedInGauge->airspeed;
        // draw tape arrow
        passedInGauge->device->drawTriangle(TAPE_MARGIN_LEFT + TAPE_WIDTH + 2, TAPE_ZERO_OFFSET, 60, TAPE_ZERO_OFFSET - 4, 60, TAPE_ZERO_OFFSET + 4, SSD1306_WHITE);
        passedInGauge->device->drawFastHLine(TAPE_MARGIN_LEFT, TAPE_ZERO_OFFSET, 4, SSD1306_WHITE);
        // draw tape
        passedInGauge->device->drawRect(TAPE_MARGIN_LEFT, -AIRSPEED_MAX + TAPE_ZERO_OFFSET + passedInGauge->airspeed + 1, TAPE_WIDTH, AIRSPEED_MAX, SSD1306_WHITE);
        // draw tape markers
        for (uint16_t gaugeValue = AIRSPEED_MAX; gaugeValue >= TAPE_SCALE; gaugeValue = gaugeValue - TAPE_SCALE){
            // 100s - draw major tick mark
            if (gaugeValue % (TAPE_SCALE * 4) == 0){
                passedInGauge->device->drawFastHLine(TAPE_MARGIN_LEFT + TAPE_WIDTH - TAPE_TICK_MAJOR_WIDTH, -gaugeValue + TAPE_ZERO_OFFSET + passedInGauge->airspeed + 1, TAPE_TICK_MAJOR_WIDTH, SSD1306_WHITE);
            } else {
                // draw minor tick marks
                passedInGauge->device->drawFastHLine(TAPE_MARGIN_LEFT + TAPE_WIDTH - TAPE_TICK_MINOR_WIDTH, -gaugeValue + TAPE_ZERO_OFFSET + passedInGauge->airspeed + 1, TAPE_TICK_MINOR_WIDTH, SSD1306_WHITE);
            }
            // draw tick mark numerical value
            passedInGauge->device->setCursor(TAPE_MARGIN_LEFT + TAPE_WIDTH - TAPE_TICK_MAJOR_WIDTH - 17, -gaugeValue + TAPE_ZERO_OFFSET + passedInGauge->airspeed - 3);  
            if (gaugeValue > 0 && gaugeValue < 100){
                passedInGauge->device->print("0");
                passedInGauge->device->print(gaugeValue); 
            } else if(gaugeValue > 0){
                passedInGauge->device->print(gaugeValue); 
            } // do nothing
        }
        
        // draw data pane
        passedInGauge->device->fillRect(0, 110, 60, 18, SSD1306_BLACK);
        passedInGauge->device->drawRect(0, 110, 60, 18, SSD1306_WHITE);
        
        //draw mach number
        /*
        display.setCursor(2, 112);
        display.print("Mach:");
        float tmpMach = passedInGauge->airspeed / 762.0F;
        display.print(".000");
        */

        //PROB: draw confidence value
        if (passedInGauge->device == &display2){
            passedInGauge->device->setCursor(2, 120);
            passedInGauge->device->write(0xF0);
            if (passedInGauge->variance < 100){
                passedInGauge->device->print(" ");
            }
            if (passedInGauge->variance < 10){
                passedInGauge->device->print(" ");
            }
            passedInGauge->device->print((int) roundf(passedInGauge->variance));
            passedInGauge->device->print("kts");
        }
        
        passedInGauge->device->display();
    }
}