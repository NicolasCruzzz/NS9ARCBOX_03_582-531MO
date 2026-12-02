
#include <Arduino.h>
#include <Bounce2.h>
#include <MicroOscSlip.h>

// Broches des boutons
const int BUTTON_PIN_1 = 2;
const int BUTTON_PIN_2 = 4;
const int BUTTON_PIN_3 = 6;

// Broches des LED
const int LED_PIN_1 = 3;
const int LED_PIN_2 = 5;
const int LED_PIN_3 = 7;

// Création des boutons
Bounce2::Button but0;
Bounce2::Button but1;
Bounce2::Button but2;

// Communication OSC
MicroOscSlip<128> monOsc(&Serial);

void setup()
{
    Serial.begin(115200);

    // Configuration des boutons
    but0.attach(BUTTON_PIN_1, INPUT_PULLUP);
    but0.setPressedState(LOW);

    but1.attach(BUTTON_PIN_2, INPUT_PULLUP);
    but1.setPressedState(LOW);

    but2.attach(BUTTON_PIN_3, INPUT_PULLUP);
    but2.setPressedState(LOW);

    // Configuration des LED
    pinMode(LED_PIN_1, OUTPUT);
    pinMode(LED_PIN_2, OUTPUT);
    pinMode(LED_PIN_3, OUTPUT);

    // LED allumées au départ
    digitalWrite(LED_PIN_1, HIGH);
    digitalWrite(LED_PIN_2, HIGH);
    digitalWrite(LED_PIN_3, HIGH);
}

void loop()
{
    // Mise à jour des boutons
    but0.update();
    but1.update();
    but2.update();

    // BOUTON 1
    digitalWrite(LED_PIN_1, but0.isPressed() ? LOW : HIGH);

    if (but0.pressed()) {
        monOsc.sendInt("/but0", 1);
    }

    if (but0.released()) {
        monOsc.sendInt("/but0", 0);
    }

    // BOUTON 2
    digitalWrite(LED_PIN_2, but1.isPressed() ? LOW : HIGH);

    if (but1.pressed()) {
        monOsc.sendInt("/but1", 1);
    }

    if (but1.released()) {
        monOsc.sendInt("/but1", 0);
    }

    // BOUTON 3
    digitalWrite(LED_PIN_3, but2.isPressed() ? LOW : HIGH);

    if (but2.pressed()) {
        monOsc.sendInt("/but2", 1);
    }

    if (but2.released()) {
        monOsc.sendInt("/but2", 0);
    }
}
