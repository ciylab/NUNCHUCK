#include <WiiChuck.h>
#define ZERO 512
#define SENSITIVITY 200.0

Accessory nunchuck;
float gX, gY, gZ;
float roll, pitch;

void setup() {
    delay(1000);
    Serial.begin(115200);
    Serial.println("Chargement ...");
    nunchuck.begin();
    nunchuck.type = NUNCHUCK;
}

void loop() {
    gX = (nunchuck.getAccelX() - ZERO) / SENSITIVITY;
    gY = (nunchuck.getAccelY() - ZERO) / SENSITIVITY;
    gZ = (nunchuck.getAccelZ() - ZERO) / SENSITIVITY;
    Serial.println("-------------------------------------------");
    nunchuck.readData();    // Lire les entrees et les ecrire dans values[]
    Serial.print("JoyX = ");
    Serial.println(nunchuck.getJoyX());//Joystick axe X
    Serial.print("JoyY = ");
    Serial.println(nunchuck.getJoyY());//Joystick axe Y
    roll = atan2(gX, gZ) * 180.0 / PI; // entre -180 et 180
    Serial.print("roll = ");
    Serial.println(map(roll, -180, 180, 0, 4095));
    pitch = atan2(gY, sqrt(gX * gX + gZ * gZ)) * 180.0 / PI;
    Serial.print("pitch = ");
    Serial.println(map(pitch, -90, 90, 0, 4095)); // entre -90 et 90
    Serial.print("BoutonZ = ");
    Serial.println(nunchuck.values[10]);//Bouton Z
    Serial.print("BoutonC = ");
    Serial.println(nunchuck.values[11]);//Bouton C
    delay(500);
}
