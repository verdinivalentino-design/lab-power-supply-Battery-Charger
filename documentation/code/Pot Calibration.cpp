#include <Arduino.h>

// As the pot saves its last resistance value,
// this code should only be run once, and then replaced by the supply code.

// Target resistance values come from bench testing with a real pot,
// then get placed here.

// CURRENT POT
const int ics = 12;
const int iinc = 25;
const int iud = 13;
const int iresistance = 1200;

const int currentPot[] = {ics, iinc, iud, iresistance};

// VOLTAGE POT
const int vcs = 18;
const int vinc = 19;
const int vud = 21;
const int vresistance = 6000;

const int voltagePot[] = {vcs, vinc, vud, vresistance};






// POT CONFIG FUNCTION
void potCalibration(const int pot[4]) {
  int cs = pot[0];
  int inc = pot[1];
  int ud = pot[2];
  int resistance = pot[3];

  pinMode(cs, OUTPUT);
  digitalWrite(cs, LOW);    // En LOW habilita la reacción a pulsos

  /* Como no sabemos qué resistencia tiene, llevamos primero a un extremo
     y de ahí bajamos hasta la resistencia necesaria */

  /* End Limit set */
  digitalWrite(inc, HIGH);  // Reposo en HIGH; actúa en flanco descendente (HIGH -> LOW)
  pinMode(inc, OUTPUT);

  digitalWrite(ud, HIGH);   // Sentido hacia el extremo de referencia
  pinMode(ud, OUTPUT);

  for (int pulses = 0; pulses <= 100; pulses = pulses + 1) {
    digitalWrite(inc, LOW);
    delayMicroseconds(10);
    digitalWrite(inc, HIGH);
    delayMicroseconds(10);
  }



  // Una vez llevado al extremo, bajamos a la resistencia deseada
  int resistancePulses = (10000 - resistance) / 100; // ~100 ohms por paso en 10 kohms
  resistancePulses = constrain(resistancePulses, 0, 99);

  digitalWrite(ud, LOW);    // Sentido opuesto para bajar la resistencia
  pinMode(ud, OUTPUT);

  for (int pulses = 0; pulses < resistancePulses; pulses = pulses + 1) {
    digitalWrite(inc, LOW);
    delayMicroseconds(10);
    digitalWrite(inc, HIGH);
    delayMicroseconds(10);
  }

  digitalWrite(inc, HIGH);
  delayMicroseconds(10);
  digitalWrite(cs, HIGH);   // Sube CS con INC en HIGH, guarda y bloquea
}

void setup() {
  potCalibration(voltagePot);
  potCalibration(currentPot);
}

void loop() {
}