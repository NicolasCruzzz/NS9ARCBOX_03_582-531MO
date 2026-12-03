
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

// Gestion du jeu
int boutonActif = -1;

bool cooldown = false;

unsigned long tempsCooldown = 0;
const unsigned long COOLDOWN_DURATION = 1500;

// Choisir un bouton aléatoire
void choisirBouton()
{
    boutonActif = random(0, 3);

    // Éteindre toutes les LED
    digitalWrite(LED_PIN_1, LOW);
    digitalWrite(LED_PIN_2, LOW);
    digitalWrite(LED_PIN_3, LOW);

    // Allumer uniquement le bouton choisi
    if (boutonActif == 0) {
        digitalWrite(LED_PIN_1, HIGH);
    }
    else if (boutonActif == 1) {
        digitalWrite(LED_PIN_2, HIGH);
    }
    else {
        digitalWrite(LED_PIN_3, HIGH);
    }
}

// Commencer le cooldown
void commencerCooldown()
{
    // Éteindre toutes les LED
    digitalWrite(LED_PIN_1, LOW);
    digitalWrite(LED_PIN_2, LOW);
    digitalWrite(LED_PIN_3, LOW);

    // Désactiver le bouton actif
    boutonActif = -1;

    // Démarrer le cooldown
    cooldown = true;
    tempsCooldown = millis();
}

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

    // Initialiser le hasard
    randomSeed(analogRead(A0));

    // Premier bouton aléatoire
    choisirBouton();
}

void loop()
{
    // Actualiser les boutons
    but0.update();
    but1.update();
    but2.update();

    // Gestion du cooldown
    if (cooldown) {

        if (millis() - tempsCooldown >= COOLDOWN_DURATION) {
            cooldown = false;
            choisirBouton();
        }

        return;
    }

    // BOUTON 1
    if (but0.pressed()) {

        if (boutonActif == 0) {
            monOsc.sendInt("/but0", 1);
        }

        commencerCooldown();
    }

    // BOUTON 2
    else if (but1.pressed()) {

        if (boutonActif == 1) {
            monOsc.sendInt("/but1", 1);
        }

        commencerCooldown();
    }

    // BOUTON 3
    else if (but2.pressed()) {

        if (boutonActif == 2) {
            monOsc.sendInt("/but2", 1);
        }

        commencerCooldown();
    }
}
