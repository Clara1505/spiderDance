#include "trajectory.h"

/* Basic moves */
/*
  stand(0); // hold the pose n ms
  sit(0); // hold the pose n ms

  step_forward(2); 
  step_backward(2);

  turn_left(2);
  turn_right(2);
*/


void Trajectory::setup() {
  stand(0);
  step_forward(5);
  turn_left(4);
  step_backward(4);
  turn_right(5);
  sit(0);
}

/* Advanced moves */

/*
  crab_step_left(2); // repeat step n times 
  crab_step_right(2); // repeat step n times 

  rave(4, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms 
  say_hello(4, 0, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms, leg ID (0,1,2 or 3)
   
  flex(4, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms 
  applaud_wave(4, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms 
  applaud_sym(4, 0, 0);  // repeat move n times, hold the first pose n ms, hold the second pose n ms 

  tap_leg(4, 0, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms, leg ID (0,1,2 or 3)      

  scratch(2000); // hold the pose n ms       
  pls(2000);  // hold the pose n ms      
  bolting(1000, 1); // hold the pose n ms, leg id (0 OR 1)      
  sputnik(2000);  // hold the pose n ms
  wings(4, 0, 0);  // repeat move n times, hold the first pose n ms, hold the second pose n ms 

  shuriken(2, 100, 50); // repeat move n times, hold the first pose n ms, hold the second pose n ms
  skater(4, 100, 100); // repeat move n times, hold the first pose n ms, hold the second pose n ms
  zouk(3, 0, 100, 313); // repeat move n times, hold the first pose n ms, hold the second pose n ms, set the speed of the leg movements (min model->stand_sit_speed/1.6 --> max model->leg_speed)
  walk_dominance(2, 500); // repeat move n times, set the speed of the leg movements (min model->stand_sit_speed/2.0 --> max model->leg_speed)

  deep_sleep(2000); // Deep sleep during n seconds


*/