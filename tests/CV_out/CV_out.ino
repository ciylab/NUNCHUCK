#include <SPI.h>

#define CS PA4

void writeMCP4922(int canal, uint16_t valeur) {
    valeur &= 0x0FFF; 
    uint16_t commande = 0x3000 | valeur; 

    if (canal == 1) {
        commande |= 0x8000; // Sélectionne le canal B si canal == 1
    }

    digitalWrite(CS, LOW);
    SPI.transfer(highByte(commande));
    SPI.transfer(lowByte(commande));
    digitalWrite(CS, HIGH);
}

void setup() {
    pinMode(CS, OUTPUT);
    digitalWrite(CS, HIGH);    
    SPI.begin();
    // Optionnel mais recommandé : configure la vitesse et le mode SPI
    SPI.beginTransaction(SPISettings(2000000, MSBFIRST, SPI_MODE0));
}

void loop() {
    // 1. Sortie au maximum (Environ 5V si VREF = 5V)
    writeMCP4922(0, 4095);        // Canal A
    writeMCP4922(1, 2048);        // Canal B
    delay(500); // Attend 1 seconde

    // 2. Sortie au minimum (0V)
    writeMCP4922(0, 0);        // Canal A
    writeMCP4922(1, 0);        // Canal B
    delay(500); // Attend 1 seconde
}
