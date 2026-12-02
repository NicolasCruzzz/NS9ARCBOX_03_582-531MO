#include <Arduino.h>
#include <Bounce2.h>
#include <MicroOscSlip.h>

const int BUTTON_PIN = 2;

Bounce2::Button but0;
MicroOscSlip<128> monOsc(&Serial);

void setup() {
    Serial.begin(115200);

    but0.attach(BUTTON_PIN, INPUT_PULLUP);
    but0.setPressedState(LOW);
}

void loop() {
    but0.update();

    if (but0.pressed()) {
        monOsc.sendInt("/but0", 1);
    }

    if (but0.released()) {
        monOsc.sendInt("/but0", 0);
    }
}