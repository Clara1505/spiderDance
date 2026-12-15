#include <Servo.h>

//#define ROBOT 4    // ORANGE A
//#define ROBOT 9    // YELLOW A
//#define ROBOT 10   // PINK A
//#define ROBOT 15   // FLUO GREEN B

#ifndef ROBOT
#error "Choisir le ROBOT en haut du fichier"
#endif

const int pins[12] = {4, 2, 3, 7, 5, 6, 16, 14, 15, 19, 17, 18};

const char* names[12] = {
  "R2 hanche", "R2 femur", "R2 tibia",
  "R1 hanche", "R1 femur", "R1 tibia",
  "L1 hanche", "L1 femur", "L1 tibia",
  "L2 hanche", "L2 femur", "L2 tibia"
};

const int pose[12] = {
  125, 22, 87,
  55, 158, 94,
  55, 158, 94,
  125, 22, 87
};

#if ROBOT == 4
const int limits[12][2] = {
  {45, 165}, {10, 125}, {60, 170},
  {20, 130}, {50, 170}, {5, 120},
  {5, 115}, {60, 175}, {10, 135},
  {50, 170}, {10, 130}, {55, 170}
};
#elif ROBOT == 9
const int limits[12][2] = {
  {50, 175}, {5, 125}, {35, 155},
  {15, 105}, {55, 175}, {15, 125},
  {25, 110}, {40, 155}, {15, 135},
  {40, 170}, {15, 120}, {55, 155}
};
#elif ROBOT == 10
const int limits[12][2] = {
  {50, 175}, {5, 135}, {55, 175},
  {5, 130}, {50, 175}, {5, 125},
  {5, 125}, {55, 175}, {10, 140},
  {55, 175}, {5, 135}, {40, 170}
};
#elif ROBOT == 15
const int limits[12][2] = {
  {55, 175}, {0, 145}, {55, 170},
  {5, 125}, {40, 175}, {5, 130},
  {5, 130}, {50, 175}, {10, 130},
  {50, 170}, {5, 125}, {35, 160}
};
#else
#error "ROBOT inconnu"
#endif

const int amplitude = 10;

Servo servos[12];
int base[12];

int safeAngle(int i, int angle) {
  return constrain(angle, limits[i][0], limits[i][1]);
}

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 12; i++) {
    base[i] = safeAngle(i, pose[i]);
    servos[i].attach(pins[i]);
    servos[i].write(base[i]);
    delay(20);
  }
  delay(3000);
}

void loop() {
  for (int i = 0; i < 12; i++) {
    Serial.println(names[i]);
    int moved = base[i] + amplitude;
    if (moved > limits[i][1]) {
      moved = base[i] - amplitude;
    }
    servos[i].write(safeAngle(i, moved));
    delay(1000);
    servos[i].write(base[i]);
    delay(1500);
  }
  delay(5000);
}
