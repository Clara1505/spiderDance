#pragma once

#include "utils/vectors.h"
#include "motion.h"
#include "legcontroller.h"
#include "spider_model_sealk.h"
#include "trajectory.h"

//#include "LowPower.h"



class Body {

    public:
        Body(LegController& legController_, SpiderModel& model_) : legController(legController_), motionController{legController_}, model{model_} {
            motionController.setModel(&model);
        }
        /*
         * Initialize all legs with correct orientation (lambda functions)
         * and calibration value for the correction of the leg.
         * Calibration is based for {100, 70, 42}
         */

        static void angles0(float angles[3]){
            angles[0] = 90.f + angles[0];
            angles[1] = 90.f - angles[1];
            angles[2] = angles[2]; // ton calcul revient à angles[2]
        }

        static void angles1(float angles[3]){
            angles[0] = 90.f - angles[0];
            angles[1] = 90.f + angles[1];
            angles[2] = 180.f - angles[2]; // 90 + (90 - a)
        }

        
        void init(Vectorf corrections[4]) {
            for (int i = 0; i < 4; i++) {
                int k = i * 3;
                int ids[] = {k + 0, k + 1, k + 2};
                legController.getLeg(i).init(ids, model.legs_lengths, (i == 0 || i == 3) ? angles0 : angles1);
                if (corrections)
                    legController.getLeg(i).correct(corrections[i]);
                else
                    legController.getLeg(i).correct();
            }
            motionController.initLegs();
        }

        /*
         * Execute a trajectory provided.
         * It will read the trajectory buffer and effectively execute the asked trajectory
         */
        void process(Trajectory& traj) {
            Path next;
            while (traj.getNext(next)) {
                robotBusy = true;
                unsigned long t_entry = millis();
                unsigned long move_ms = 0;
                for (int i = 0; i < next.number; ++i) {
                    unsigned long t_move = millis();
                    switch (next.type) {
                        case Path::SIT:
                            motionController.sit(next.first_pose_duration);
                            break;
                        case Path::STAND:
                            motionController.stand(next.first_pose_duration);
                            break;
                        case Path::TURN_LEFT:
                            motionController.turn_left(i >= next.number-1);
                            break;
                        case Path::TURN_RIGHT:
                            motionController.turn_right(i >= next.number-1);
                            break;
                        case Path::FORWARD:
                            motionController.step_forward();
                            break;
                        case Path::BACKWARD:
                            motionController.step_backward();
                            break;
                        case Path::CRAB_LEFT:
                            motionController.crab_step_left();
                            break;
                        case Path::CRAB_RIGHT:
                            motionController.crab_step_right();
                            break;
                        case Path::RAVE:
                            motionController.rave(i + 1 == 1, i >= next.number-1, next.first_pose_duration, next.second_pose_duration);
                            break;
                        case Path::FLEX:
                            motionController.flex(next.first_pose_duration, next.second_pose_duration);
                            break;
                        case Path::SAY_HELLO:
                            motionController.say_hello(i + 1 == 1, i >= next.number-1, next.first_pose_duration, next.second_pose_duration, next.leg_id);
                            break;
                        case Path::APPLAUD_WAVE:
                            motionController.applaud_wave(next.first_pose_duration, next.second_pose_duration);
                            break;
                        case Path::APPLAUD_SYM:
                            motionController.applaud_sym(next.first_pose_duration, next.second_pose_duration);
                            break;
                        case Path::TAP_LEG:
                            motionController.tap_leg(next.first_pose_duration, next.second_pose_duration, next.leg_id);
                            break;
                        case Path::SPUTNIK:
                            motionController.sputnik(next.first_pose_duration);
                            break;
                        case Path::SCRATCH:
                            motionController.scratch(next.first_pose_duration);
                            break;
                        case Path::PLS:
                            motionController.pls(next.first_pose_duration);
                            break;
                        case Path::WINGS:
                          motionController.wings(i + 1 == 1, i >= next.number-1, next.first_pose_duration, next.second_pose_duration);
                            break;
                        case Path::BOLTING:
                            motionController.bolting(next.first_pose_duration, next.leg_id);
                            break;
                        case Path::SHURIKEN:
                            motionController.shuriken(next.first_pose_duration, next.second_pose_duration);
                            break;
                        case Path::SKATER:
                          motionController.skater(next.first_pose_duration, next.second_pose_duration);
                            break;
                        case Path::ZOUK:
                          motionController.zouk(i >= next.number-1, next.first_pose_duration, next.second_pose_duration, next.movement_speed);
                            break;
                        case Path::WALK_DOMINANCE:
                            motionController.walk_dominance(i + 1 == 1, i >= next.number-1, next.movement_speed);
                            break;                                                       
                    };
                    legController.process_orders();
                    move_ms += millis() - t_move;
                }
                idleDelay(300);
                robotBusy = false;

                // SpiderDance : mémorise la durée, lisible par GET /api/timing
                lastTiming.type = next.type;
                lastTiming.n = next.number;
                lastTiming.move_ms = move_ms;
                lastTiming.total_ms = millis() - t_entry;
                lastTiming.seq++;
            }
        }




    private:
        Motion motionController;
        SpiderModel& model;

    protected:
        LegController& legController;


};