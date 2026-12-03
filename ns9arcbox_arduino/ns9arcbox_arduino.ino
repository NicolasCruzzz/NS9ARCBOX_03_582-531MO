
#include <Arduino.h>
#include <Bounce2.h>
#include <MicroOscSlip.h>

// Broches des boutons
const int BUTTON_PIN_1 = 2;
const int BUTTON_PIN_2 = 4;

// Broches des LED
const int LED_PIN_1 = 3;
const int LED_PIN_2 = 5;

// Création des boutons
Bounce2::Button but0;
Bounce2::Button but1;

// Communication OSC
MicroOscSlip<128> monOsc(&Serial);

// Gestion du jeu
int boutonActif = -1;

bool cooldown = false;

unsigned long tempsCooldown = 0;
const unsigned long COOLDOWN_DURATION = 500;

// Choisir un bouton aléatoire
void choisirBouton()
{
    boutonActif = random(0, 2);

    // Éteindre les deux LED
    digitalWrite(LED_PIN_1, LOW);
    digitalWrite(LED_PIN_2, LOW);

    // Allumer le bouton choisi
    if (boutonActif == 0) {
        digitalWrite(LED_PIN_1, HIGH);
    }
    else {
        digitalWrite(LED_PIN_2, HIGH);
    }
}

// Commencer le cooldown
void commencerCooldown()
{
    // Éteindre les deux LED
    digitalWrite(LED_PIN_1, LOW);
    digitalWrite(LED_PIN_2, LOW);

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

    // Configuration des LED
    pinMode(LED_PIN_1, OUTPUT);
    pinMode(LED_PIN_2, OUTPUT);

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

        // Envoyer OSC seulement si le bouton 1 est actif
        if (boutonActif == 0) {
            monOsc.sendInt("/but0", 1);
        }

        commencerCooldown();
    }

    // BOUTON 2
    else if (but1.pressed()) {

        // Envoyer OSC seulement si le bouton 2 est actif
        if (boutonActif == 1) {
            monOsc.sendInt("/but1", 1);
        }

        commencerCooldown();
    }
}
