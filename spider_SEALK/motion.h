#pragma once

#include "utils/vectors.h"

#include "spider_model_sealk.h"
#include "legcontroller.h"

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

enum StepOp : uint8_t {
  OP_SET_SPEED,   // param = speedId
  OP_MOVE,        // leg, x, y, z
  OP_WAIT,        // -
  OP_DELAY_MS,    // ms (uint16)
  OP_END
};

enum SpeedId : uint8_t {
  SPD_LEG,
  SPD_BODY,
  SPD_ROT,
  SPD_STAND_SIT
};

struct Step {
  uint8_t op;
  uint8_t a;      // leg or speedId
  int16_t x;
  int16_t y;
  int16_t z;
  uint16_t t;     // delay ms
};

class Motion {
    public:

        Motion(LegController& legController_);

        void setModel(SpiderModel* model_){
            model = model_;
        }

        //void path(const Vectorf& direction, const Vectorf& attitude) override;
        
        /*
         * Initialize legs current position and compute turn points
         */
        void initLegs();

        /*
         * Compute leg positions to turn left
         * lastmovement - if true, will finish with leg at center position,
         * otherwise, will keep leg at turn position
         */
        void turn_left(bool lastmovement = true);

        /*
         * Compute leg positions to turn left
         * lastmovement - if true, will finish with leg at center position,
         * otherwise, will keep leg at turn position
         */
        void turn_right(bool lastmovement = true);

        /*
         * Compute positions to go forward
         */
        void step_forward();
        /*
         * Compute positions to go backward
         */
        void step_backward();
        
        /**
         * @brief 
         * say hello with the leg `leg` with `hello_count` iteration.
         */
        void say_hello(bool firstmovement = false, bool lastmovement = true, uint16_t first_duration = 0, uint16_t second_duration = 0, uint8_t leg_id = 0);


        /*
         * Compute positions to sit
         */
        void sit(uint16_t duration = 0);
        /*
         * Compute positions to stand
         */
        void stand(uint16_t duration = 0);

        /**
         * Rave movement inspired from the crab rave.
         */
        void rave(bool firstmovement = false, bool lastmovement = true, uint16_t first_duration = 0, uint16_t second_duration = 0);

        void crab_step_left();

        void crab_step_right();
        
        /*
        * Make the spider bump the ground
        */
        void flex(uint16_t first_duration = 0, uint16_t second_duration = 0);

    
        void applaud_wave(uint16_t first_duration = 0, uint16_t second_duration = 0);
        void applaud_sym(uint16_t first_duration = 0, uint16_t second_duration = 0);
        void tap_leg(uint16_t first_duration = 0, uint16_t second_duration = 0, uint8_t leg_id = 0);
        void sputnik(uint16_t duration = 2000);
        void scratch(uint16_t duration = 2000);
        void pls(uint16_t duration = 2000);
        void bolting(uint16_t duration = 2000, uint8_t leg_id = 0);
        void wings(bool firstmovement = false, bool lastmovement = true, uint16_t first_duration = 0, uint16_t second_duration = 0);
        void shuriken(uint16_t first_duration = 0, uint16_t second_duration = 0);
        void skater(uint16_t first_duration = 0, uint16_t second_duration = 0);
        void zouk(bool lastmovement = true, uint16_t first_duration = 0, uint16_t second_duration = 0, uint16_t movement_speed = 500);
        void walk_dominance(bool firstmovement = false, bool lastmovement = true, uint16_t movement_speed = 500);

        
        // Helpers "values"
        inline float X0() const { return model->x_default; }
        inline float Y0() const { return model->y_step; }
        inline float Z0() const { return model->z_default; }
        inline float ZS() const { return model->z_stand; }
        inline float ZU() const { return model->z_up; }

        // Helpers "speed"
        inline void spLeg()      { current_speed = model->leg_speed; }
        inline void spBody()     { current_speed = model->body_speed; }
        inline void spRot()      { current_speed = model->rotation_speed; }
        inline void spStandSit() { current_speed = model->stand_sit_speed; }

        // Helpers "wait"
        inline void W() { legWait(); }

        // Move with/without wait
        inline void M(uint8_t leg, float x, float y, float z) { legMove(leg, {x,y,z}, false); }
        inline void MW(uint8_t leg, float x, float y, float z) { legMove(leg, {x,y,z}, true); }

        // Other patterns
        inline void upDown(uint8_t leg, float x, float y, float zDown) {
          MW(leg, x, y, ZU());
          MW(leg, KEEP, KEEP, zDown);
        }

        inline void move4(float x, float y, float z, bool wait=true) {
          M(R2, x, y, z);
          M(R1, x, y, z);
          M(L1, x, y, z);
          legMove(L2, {x,y,z}, wait);
        }

        inline void move4W(float x, float y, float z) { move4(x,y,z,true); }

        inline void bodyShift4(float r2y, float r1y, float l1y, float l2y, float z, bool wait=true) {
          M(R2, X0(), r2y, z);
          M(R1, X0(), r1y, z);
          M(L1, X0(), l1y, z);
          legMove(L2, {X0(), l2y, z}, wait);
        }

        inline void setAllZ(float z, bool wait=true) {
          M(R2, KEEP, KEEP, z);
          M(R1, KEEP, KEEP, z);
          M(L1, KEEP, KEEP, z);
          legMove(L2, {KEEP, KEEP, z}, wait);
        }

        
    private:
        Vectorf turn0;
        Vectorf turn1;
        LegController& legController;
        SpiderModel* model;

        float current_speed;
        int last_moved_leg;

        /*
         * apply default position orders
         * @param wait: should all leg go to default position one by one
         */
        void default_pos();
//        void default_pos(bool wait = false);


        /*
         * Sugar syntax to call the legcontroller to add the correct order for the leg
         * index - the index of desired leg
         * pos - the position to go
         * wait - should the spider wait for this leg to go to this position before executing next orders
         */
        void legMove(int index, Vectorf pos, bool wait = false);
        /*
         * Sugar syntax to call the legcontroller to force a wait instruction
         * This will force the controller to wait for all previous orders to complete before assigning new orders
         */
        void legWait();

        void move_all_leg(int16_t x, int16_t y, int16_t z);


};
