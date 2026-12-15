#include <Servo.h>

const int pins[12] = {4, 2, 3, 7, 5, 6, 16, 14, 15, 19, 17, 18};

const int pose[12] = {
  124, 21, 86,
  55, 158, 93,
  55, 158, 93,
  124, 21, 86
};

const int limits[12][2] = {
  {50, 175}, {5, 135}, {55, 175},
  {5, 130}, {50, 175}, {5, 125},
  {5, 125}, {55, 175}, {10, 140},
  {55, 175}, {5, 135}, {40, 170}
};

Servo servos[12];

void setup() {
  for (int i = 0; i < 12; i++) {
    servos[i].attach(pins[i]);
    servos[i].write(constrain(pose[i], limits[i][0], limits[i][1]));
    delay(20);
  }
}

void loop() {
  delay(1000);
}
