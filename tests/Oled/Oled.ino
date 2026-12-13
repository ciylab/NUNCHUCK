#include <U8x8lib.h>
#include <Wire.h>
#define OLED_VCC PB1

U8X8_SSD1306_128X32_UNIVISION_HW_I2C u8x8(U8X8_PIN_NONE);
//U8X8_SSD1306_128X32_UNIVISION_SW_I2C u8x8(PB10, PB11, 
//        /* reset=*/ U8X8_PIN_NONE);
void setup(void) {
    //delay(500);
    //u8x8.begin();
    // 1. Maintenir l'écran totalement éteint pendant 
    // la montée du rack Eurorack 
    pinMode(OLED_VCC, OUTPUT);
    digitalWrite(OLED_VCC, LOW);
    delay(500);

    // 2. Allumer l'écran d'un coup sec
    digitalWrite(OLED_VCC, HIGH);
    delay(50); // Laisse le temps à la pompe de charge 
               // de l'OLED de démarrer

    // 3. Démarrer l'I2C et l'affichage ensuite seulement
    //Wire.setSDA(PB11);
    //Wire.setSCL(PB10);
    //Wire.begin();
    //Wire.setClock(100000);
    u8x8.begin();
    u8x8.setFont(u8x8_font_7x14_1x2_r);
    u8x8.drawString(0,0,"Hello HEX!");
}

void loop(void) {
}
