#define LED PA3

void setup() {
    pinMode(LED, OUTPUT);
    pinMode(PA2, OUTPUT);
    digitalWrite(PA2, HIGH);
}

void loop() {
    digitalWrite(LED, HIGH);
    delay(500);
    digitalWrite(LED, LOW);
    delay(500);
}
