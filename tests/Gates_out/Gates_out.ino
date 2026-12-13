#define GATE_1    PB12
#define GATE_2    PB13
#define LED       PA3

const byte pins[] = {GATE_1, GATE_2, LED};

void pin_init() {
    for(int i = 0; i < 3; i++) {
        pinMode(pins[i], OUTPUT);
    }
}

void test() {
    for(int i = 0; i < 3; i++) {
        digitalWrite(pins[i], HIGH);
    }
    delay(500);
    for(int i = 0; i < 3; i++) {
        digitalWrite(pins[i], LOW);
    }
    delay(500);
}

void setup() {
    pin_init();
}

void loop() {
    test();
}
