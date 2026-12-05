#ifndef R1
#define R1 1
#endif
#ifndef R2
#define R2 0
#endif
#ifndef L1
#define L1 2
#endif
#ifndef L2
#define L2 3
#endif

#include "motion.h"

// #define PHOTOS_WAITS 1

Motion::Motion(LegController& legController_) : legController(legController_) {}

/*********************************/
/*         CORE HELPERS          */
/*********************************/

void Motion::initLegs() {
  /*   Forward
   *   y
   *   ^
   *   |
   *   o---> x
   */

  float x_side = 2.f * model->x_default + model->body_side_length;
  float y_side = 2.f * model->y_step + model->body_side_length;
  float y_side_step = model->y_step + model->body_side_length;
  float y_step = model->y_step;
  float side_diagonal = sqrt(x_side * x_side + y_step * y_step);

  float c = sqrt(x_side * x_side + y_side_step * y_side_step);
  float alpha =
      acos((side_diagonal * side_diagonal + y_side * y_side - c * c) / 2.f /
           side_diagonal / y_side);

  // Site for turn
  turn1.x = (side_diagonal - model->body_side_length) / 2.f;
  turn1.y = model->y_step / 2.f;
  turn0.x = turn1.x - y_side * cos(alpha);
  turn0.y = y_side * sin(alpha) - turn1.y - model->body_side_length;

  for (int i = 0; i < 4; i++) {
    legController.getLeg(i).setCurrentPos(
        {model->x_default, model->y_step, model->z_default});
  }
  legWait();
}

void Motion::legMove(int index, Vectorf pos, bool wait) {
  legController.addPosition({Order::POS, (uint8_t)index, current_speed, pos});
  if (wait) legWait();
}

void Motion::legWait() {
  legController.addPosition({Order::WAIT});
  legController.process_orders(); // need to actually block here
}

void Motion::move_all_leg(int16_t x, int16_t y, int16_t z) {
  for (int i = 0; i < 4; i++) {
    legMove(i, {(float)x, (float)y, (float)z}, false);
  }
  legWait();
}

/*********************************/
/*         BASIC MOVES           */
/*********************************/

void Motion::default_pos() {
  move_all_leg((int16_t)model->x_default, (int16_t)model->y_step,
               (int16_t)model->z_default);
}

void Motion::stand(uint16_t duration) {
  spStandSit();
  move_all_leg(KEEP, KEEP, (int16_t)ZS());
  delay(duration);
}

void Motion::sit(uint16_t duration) {
  spStandSit();
  move_all_leg(KEEP, KEEP, (int16_t)Z0());
  delay(duration);
}

/*********************************/
/*          WALK MOVES           */
/*********************************/

void Motion::step_forward() {
#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  // Move 1-2: front right up then down at advanced Y
  spLeg();
  upDown(R2, X0(), 2.f * Y0(), ZS());

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 3: body shift
  spBody();
  bodyShift4(Y0(), 2.f * Y0(), 0.f, 2.f * Y0(), ZS(), true);

  // Move 4-9: bring back the other legs (one by one)
  spLeg();
  upDown(R1, X0(), Y0(), ZS());
  upDown(L2, X0(), Y0(), ZS());
  upDown(L1, X0(), Y0(), ZS());
}

void Motion::step_backward() {
#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  // Move 1-2: back left up then down at advanced Y
  spLeg();
  upDown(L2, X0(), 2.f * Y0(), ZS());

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 3: body shift (specific pattern from original)
  spBody();
  // original:
  // R2: 2*y, R1: 0, L1: 2*y, L2: y
  bodyShift4(2.f * Y0(), 0.f, 2.f * Y0(), Y0(), ZS(), true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 4-9: bring back the other legs (one by one)
  spLeg();
  upDown(L1, X0(), Y0(), ZS());
  upDown(R2, X0(), Y0(), ZS());
  upDown(R1, X0(), Y0(), ZS());
}

/*********************************/
/*           ROTATION            */
/*********************************/

void Motion::turn_left(bool lastmovement) {
  spRot();

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  // sequence (kept identical, but factored)
  upDown(L1, turn1.x, turn1.y, ZS());
#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  upDown(L2, turn0.x, turn0.y, ZS());
#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  upDown(R1, turn1.x, turn1.y, ZS());
#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  upDown(R2, turn0.x, turn0.y, ZS());
#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // move body
  M(R2, turn1.x, turn1.y, ZS());
  M(R1, turn0.x, turn0.y, ZS());
  M(L1, turn0.x, turn0.y, ZS());
  legMove(L2, {turn1.x, turn1.y, ZS()}, true);

  if (lastmovement) {
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    spRot(); // keep same speed
    upDown(L1, X0(), Y0(), ZS());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    upDown(L2, X0(), Y0(), ZS());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    upDown(R1, X0(), Y0(), ZS());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    upDown(R2, X0(), Y0(), ZS());
  }

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

void Motion::turn_right(bool lastmovement) {
  spRot();

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  upDown(R2, turn1.x, turn1.y, ZS());
#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  upDown(R1, turn0.x, turn0.y, ZS());
#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  upDown(L2, turn1.x, turn1.y, ZS());
#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  upDown(L1, turn0.x, turn0.y, ZS());
#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // move body
  M(R2, turn0.x, turn0.y, ZS());
  M(R1, turn1.x, turn1.y, ZS());
  M(L1, turn1.x, turn1.y, ZS());
  legMove(L2, {turn0.x, turn0.y, ZS()}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  if (lastmovement) {
    spRot();

    // NOTE: original "turn_right" used explicit x_default/y_step for these
    // and put-down at z_stand, keep same.
    MW(R2, X0(), Y0(), ZU());
    MW(R2, X0(), Y0(), ZS());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif

    MW(R1, X0(), Y0(), ZU());
    MW(R1, X0(), Y0(), ZS());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif

    MW(L2, X0(), Y0(), ZU());
    MW(L2, X0(), Y0(), ZS());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif

    MW(L1, X0(), Y0(), ZU());
    MW(L1, X0(), Y0(), ZS());
  }

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

/*********************************/
/*         ADVANCED MOVES        */
/*********************************/

void Motion::crab_step_left() {
#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  // Move 1-2: front left step sideways
  spLeg();
  upDown(L1, X0() + Y0(), Y0(), ZS());

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 3: body shift (kept identical mapping)
  spBody();
  // original:
  // L1: (x0,y0), L2:(x0-y,y0), R1:(x0+y,y0), R2:(x0+y,y0)
  M(L1, X0(), Y0(), ZS());
  M(L2, X0() - Y0(), Y0(), ZS());
  M(R1, X0() + Y0(), Y0(), ZS());
  legMove(R2, {X0() + Y0(), Y0(), ZS()}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // bring back the other legs
  spLeg();
  upDown(L2, X0(), Y0(), ZS());
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  upDown(R1, X0(), Y0(), ZS());
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  upDown(R2, X0(), Y0(), ZS());

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

void Motion::crab_step_right() {
#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  // Move 1-2: front right step sideways
  spLeg();
  upDown(R2, X0() + Y0(), Y0(), ZS());

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 3: body shift
  spBody();
  // original:
  // R2:(x0,y0), R1:(x0-y,y0), L1:(x0+y,y0), L2:(x0+y,y0)
  M(R2, X0(), Y0(), ZS());
  M(R1, X0() - Y0(), Y0(), ZS());
  M(L1, X0() + Y0(), Y0(), ZS());
  legMove(L2, {X0() + Y0(), Y0(), ZS()}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // bring back the other legs
  spLeg();
  upDown(R1, X0(), Y0(), ZS());
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  upDown(L2, X0(), Y0(), ZS());
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  upDown(L1, X0(), Y0(), ZS());

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

void Motion::rave(bool firstmovement, bool lastmovement, uint16_t first_duration,
                  uint16_t second_duration) {
  spBody();

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  if (firstmovement) {
    // three "upDown to y=10" + one slide (no up)
    upDown(R2, KEEP, 10, ZS());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    upDown(L2, KEEP, 10, ZS());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    upDown(R1, KEEP, 10, ZS());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    // slide L1 (no up)
    legMove(L1, {KEEP, 10, ZS()}, true);
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
  }

  // wave left
  legMove(R2, {KEEP, KEEP, -80}, false);
  legMove(R1, {KEEP, KEEP, -80}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  legMove(L1, {KEEP, KEEP, Z0()}, false);
  legMove(L2, {KEEP, KEEP, Z0()}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  delay(first_duration);

  // wave right
  legMove(L1, {KEEP, KEEP, -80}, false);
  legMove(L2, {KEEP, KEEP, -80}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  legMove(R2, {KEEP, KEEP, Z0()}, false);
  legMove(R1, {KEEP, KEEP, Z0()}, true);

  delay(second_duration);

  if (lastmovement) {
#ifdef PHOTOS_WAITS
    delay(2000);
#endif

    // body back horizontal
    setAllZ(ZS(), true);

#ifdef PHOTOS_WAITS
    delay(2000);
#endif

    // reset all legs to default via repeated upDown
    spBody(); // original was body_speed at start; keep same style
    upDown(R2, X0(), Y0(), ZS());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    upDown(R1, X0(), Y0(), ZS());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    upDown(L1, X0(), Y0(), ZS());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    upDown(L2, X0(), Y0(), ZS());
  }

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

void Motion::flex(uint16_t first_duration, uint16_t second_duration) {
  spStandSit();

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  sit(first_duration);
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  stand(second_duration);
#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

void Motion::say_hello(bool firstmovement, bool lastmovement,
                      uint16_t first_duration, uint16_t second_duration,
                      uint8_t leg_id) {
  spRot();

  if (firstmovement) {
#ifdef PHOTOS_WAITS
    delay(5000);
#endif
    MW(leg_id, KEEP, KEEP, ZU());
    MW(leg_id, 20, 80, 60);
  }

  MW(leg_id, KEEP, KEEP, 80);
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  delay(first_duration);

  MW(leg_id, KEEP, KEEP, 60);
  delay(second_duration);

  if (lastmovement) {
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    MW(leg_id, X0(), Y0(), ZU());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    MW(leg_id, KEEP, KEEP, ZS());
#ifdef PHOTOS_WAITS
    delay(3000);
#endif
  }

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
}

void Motion::applaud_sym(uint16_t first_duration, uint16_t second_duration) {
  spLeg();
#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  // pair 1: (R2, L2)
  legMove(R2, {KEEP, KEEP, ZU()}, false);
  legMove(L2, {KEEP, KEEP, ZU()}, true);
  delay(first_duration);
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  legMove(R2, {KEEP, KEEP, ZS()}, false);
  legMove(L2, {KEEP, KEEP, ZS()}, true);
  delay(second_duration);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // pair 2: (R1, L1)
  legMove(R1, {KEEP, KEEP, ZU()}, false);
  legMove(L1, {KEEP, KEEP, ZU()}, true);
  delay(first_duration);
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  legMove(R1, {KEEP, KEEP, ZS()}, false);
  legMove(L1, {KEEP, KEEP, ZS()}, true);
  delay(second_duration);

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

void Motion::applaud_wave(uint16_t first_duration, uint16_t second_duration) {
  spLeg();
#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  auto tap = [&](uint8_t leg) {
    MW(leg, KEEP, KEEP, ZU());
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    delay(first_duration);
    MW(leg, KEEP, KEEP, ZS());
    delay(second_duration);
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
  };

  tap(R2);
  tap(R1);
  tap(L2);
  tap(L1);

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

void Motion::tap_leg(uint16_t first_duration, uint16_t second_duration,
                     uint8_t leg_id) {
  spRot();
#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  MW(leg_id, KEEP, KEEP, ZU());
  delay(first_duration);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  MW(leg_id, KEEP, KEEP, ZS());
  delay(second_duration);

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

void Motion::sputnik(uint16_t duration) {
  uint8_t xy_pos = 90;
  uint8_t z_pos_up = 80;

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  sit();

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  spLeg();
  M(R2, xy_pos, xy_pos, z_pos_up);
  M(R1, xy_pos, xy_pos, z_pos_up);
  M(L1, xy_pos, xy_pos, z_pos_up);
  legMove(L2, {xy_pos, xy_pos, z_pos_up}, true);

  delay(duration);

  // back to default sitting
  M(R2, X0(), Y0(), Z0());
  M(R1, X0(), Y0(), Z0());
  M(L1, X0(), Y0(), Z0());
  legMove(L2, {X0(), Y0(), Z0()}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  stand();

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

void Motion::scratch(uint16_t duration) {
  spStandSit();

  uint8_t x_inter = 110;
  uint8_t y_inter = 70;
  uint8_t z_inter = 70;

  uint8_t x_pos = 135;
  uint8_t y_pos = 80;
  uint8_t z_pos = 10;

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  sit();

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  spLeg();

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // intermediary
  M(R2, x_inter, y_inter, z_inter);
  M(R1, x_inter, y_inter, z_inter);
  M(L1, x_inter, y_inter, z_inter);
  legMove(L2, {x_inter, y_inter, z_inter}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // flatten
  M(R2, x_pos, y_pos, z_pos);
  M(R1, x_pos, y_pos, z_pos);
  M(L1, x_pos, y_pos, z_pos);
  legMove(L2, {x_pos, y_pos, z_pos}, true);

  delay(duration);

  // back intermediary
  M(R2, x_inter, y_inter, z_inter);
  M(R1, x_inter, y_inter, z_inter);
  M(L1, x_inter, y_inter, z_inter);
  legMove(L2, {x_inter, y_inter, z_inter}, true);

  // tips up at default XY
  M(R2, X0(), Y0(), ZU());
  M(R1, X0(), Y0(), ZU());
  M(L1, X0(), Y0(), ZU());
  legMove(L2, {X0(), Y0(), ZU()}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  stand();

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

void Motion::pls(uint16_t duration) {
  uint8_t x_inter = 110;
  uint8_t y_inter = 70;
  uint8_t z_inter = 70;

  uint8_t x_pos = 160;
  uint8_t y_pos = 10;
  uint8_t z_pos = 10;

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  sit();

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  spLeg();

  // intermediary
  M(R2, x_inter, y_inter, z_inter);
  M(R1, x_inter, y_inter, z_inter);
  M(L1, x_inter, y_inter, z_inter);
  legMove(L2, {x_inter, y_inter, z_inter}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // flatten
  M(R2, x_pos, y_pos, z_pos);
  M(R1, x_pos, y_pos, z_pos);
  M(L1, x_pos, y_pos, z_pos);
  legMove(L2, {x_pos, y_pos, z_pos}, true);

  delay(duration);

  // back intermediary
  M(R2, x_inter, y_inter, z_inter);
  M(R1, x_inter, y_inter, z_inter);
  M(L1, x_inter, y_inter, z_inter);
  legMove(L2, {x_inter, y_inter, z_inter}, true);

  // tips up at default XY
  M(R2, X0(), Y0(), ZU());
  M(R1, X0(), Y0(), ZU());
  M(L1, X0(), Y0(), ZU());
  legMove(L2, {X0(), Y0(), ZU()}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  stand();

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

void Motion::bolting(uint16_t duration, uint8_t leg_id) {
  uint8_t x_pos = 30;
  uint8_t y_pos = 150;
  uint8_t z_pos = 35;

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  spLeg();

  bool diagA = (leg_id == 0 || leg_id == 2);
  uint8_t a = diagA ? R2 : R1;
  uint8_t b = diagA ? L2 : L1;

  // both up
  legMove(a, {KEEP, KEEP, ZU()}, false);
  legMove(b, {KEEP, KEEP, ZU()}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // spread
  legMove(a, {x_pos, y_pos, z_pos}, false);
  legMove(b, {x_pos, y_pos, z_pos}, true);

  delay(duration);

  // back to default XY, still up
  legMove(a, {X0(), Y0(), ZU()}, false);
  legMove(b, {X0(), Y0(), ZU()}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // put down
  legMove(a, {KEEP, KEEP, ZS()}, false);
  legMove(b, {KEEP, KEEP, ZS()}, true);

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

void Motion::wings(bool firstmovement, bool lastmovement, uint16_t first_duration,
                   uint16_t second_duration) {
  uint8_t z_wings_up = 70;
  uint8_t z_wings_down = 0;
  uint8_t z_inter = 35;

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  if (firstmovement) {
    sit(0);

#ifdef PHOTOS_WAITS
    delay(2000);
#endif

    spLeg();
    move_all_leg(KEEP, KEEP, z_inter);

#ifdef PHOTOS_WAITS
    delay(2000);
#endif

    move_all_leg(140, 0, z_wings_down);
  }

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  move_all_leg(KEEP, KEEP, z_wings_up);
  delay(first_duration);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  move_all_leg(KEEP, KEEP, z_wings_down);
  delay(second_duration);

  if (lastmovement) {
#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    move_all_leg((int16_t)X0(), (int16_t)Y0(), z_inter);

#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    move_all_leg(KEEP, KEEP, (int16_t)Z0());

#ifdef PHOTOS_WAITS
    delay(2000);
#endif
    stand(0);
  }

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}

void Motion::shuriken(uint16_t first_duration, uint16_t second_duration) {
  current_speed = model->stand_sit_speed / 2.0;

  legMove(R2, {15, 60, -60}, false);
  legMove(R1, {60, 0, -60}, false);
  legMove(L2, {0, 60, -60}, false);
  legMove(L1, {60, 0, -60}, true);

  delay(first_duration);

  move_all_leg((int16_t)X0(), (int16_t)Y0(), (int16_t)ZS());
  delay(second_duration);
}

void Motion::skater(uint16_t first_duration, uint16_t second_duration) {
  (void)first_duration;
  (void)second_duration;

  spLeg();

  int8_t z_up_pos = -25;
  uint8_t x_up_pos = 100;
  uint8_t y_up_pos = 70;

  for (int i = 0; i < 4; i++) {
    legMove(i, {X0(), Y0(), ZS()}, true);
    legMove(i, {x_up_pos, y_up_pos, z_up_pos}, true);
    legMove(i, {X0(), Y0(), ZS()}, true);
  }
}

void Motion::zouk(bool lastmovement, uint16_t first_duration,
                  uint16_t second_duration, uint16_t movement_speed) {
  uint8_t y_one = 30;
  uint8_t y_two = 70;
  uint8_t x_one = 90;
  uint8_t x_two = 50;

  if (movement_speed < model->stand_sit_speed / 1.6) {
    movement_speed = model->stand_sit_speed / 1.6;
  } else if (movement_speed > model->leg_speed) {
    movement_speed = model->leg_speed;
  }
  current_speed = movement_speed;

  // forward
  bodyShift4(y_one, y_two, y_one, y_two, ZS(), true);
  delay(first_duration);

  // right
  M(R2, x_one, Y0(), KEEP);
  M(R1, x_one, Y0(), KEEP);
  M(L1, x_two, Y0(), KEEP);
  legMove(L2, {x_two, Y0(), KEEP}, true);
  delay(second_duration);

  // backward
  bodyShift4(y_two, y_one, y_two, y_one, KEEP, true);
  delay(first_duration);

  // left
  M(R2, x_two, Y0(), KEEP);
  M(R1, x_two, Y0(), KEEP);
  M(L1, x_one, Y0(), KEEP);
  legMove(L2, {x_one, Y0(), KEEP}, true);
  delay(second_duration);

  if (lastmovement) {
    move_all_leg((int16_t)X0(), KEEP, KEEP);
  }
}

void Motion::walk_dominance(bool firstmovement, bool lastmovement,
                            uint16_t movement_speed) {
  int8_t standing_pos = -90;
  int8_t up_pos = -70;
  uint8_t y_high_step = 100;

  if (movement_speed < model->stand_sit_speed / 2.0) {
    movement_speed = model->stand_sit_speed / 2.0;
  } else if (movement_speed > model->leg_speed) {
    movement_speed = model->leg_speed;
  }
  current_speed = movement_speed;

  if (firstmovement) {
    move_all_leg((int16_t)X0(), (int16_t)Y0(), standing_pos);
  }

  // R2 lift/step
  legMove(R2, {KEEP, y_high_step, up_pos}, false);
  legMove(R2, {KEEP, y_high_step, standing_pos}, true);

  current_speed = movement_speed / 2.0;

  // body shift
  legMove(R2, {KEEP, Y0(), standing_pos}, false);
  legMove(R1, {KEEP, y_high_step, standing_pos}, false);
  legMove(L1, {KEEP, 0, standing_pos}, false);
  legMove(L2, {KEEP, y_high_step, standing_pos}, true);

  current_speed = movement_speed;

  // bring back others
  legMove(R1, {KEEP, Y0(), up_pos}, false);
  legMove(R1, {KEEP, Y0(), standing_pos}, true);

  legMove(L2, {KEEP, Y0(), up_pos}, false);
  legMove(L2, {KEEP, Y0(), standing_pos}, true);

  legMove(L1, {KEEP, Y0(), up_pos}, false);
  legMove(L1, {KEEP, Y0(), standing_pos}, true);

  if (lastmovement) {
    move_all_leg(KEEP, KEEP, (int16_t)ZS());
  }
}
  