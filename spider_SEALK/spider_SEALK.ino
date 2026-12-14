#define STANDALONE 0
#define WIFI 1
#define RADIO 2

/********************************************** 
 *** SET THE VERSION OF SEALK YOU ARE USING ***
 **********************************************/
 #define SEALK WIFI
/**********************************************/

#include <Arduino.h>
#include "corrections.h"
#include "motors.h"
#include "legcontroller.h"
#include "body.h"
#include "trajectory.h"

#if SEALK == WIFI 
  #include "wifi.h"
#elif SEALK == RADIO
  #include "radio.h"
#endif


// List of servo pins connected to the Arduino
// Hip / Femur / Tibia
int servo_pin[12] = {
  4, 2, 3,     // Leg R2
  7, 5, 6,     // Leg R1
  16, 14, 15,  // Leg L1
  19, 17, 18   // Leg L2
};

/*int servo_pin[12] = {
  11, 12, 13,     // Leg R2
  2, 3, 4,     // Leg R1
  8, 9, 10,  // Leg L1
  5, 6, 7   // Leg L2
};*/
// Motors controller
Motors motors;

// On choisit le modèle d'arraignée (toutes les dimensions)
SpiderSEALK model;

// SEALK Spider have 4 legs with 3 axis (hip, femur and tibia) 
LegController legController{ motors };
Body body(legController, model);

// L'object qui gère et stock la trajectoire
Trajectory trajectory;




void setup() {
  // Open a serial communication channel
  Serial.begin(9600);
  Serial.println("SEALK Start");
  // Attach the pin to control the servo
  motors.attachServo(servo_pin);  
  motors.setLimits(limits);  
  // Init leg position at neutral (applying the calibration value)
#if BUILDING
  legController.building_pos();
#else 
  body.init(corrections);
#endif

  // Put a little delay before accepting ordering
  delay(1000);

//  Serial.print(F("Taille de x : ")); Serial.println(sizeof(x));


#if SEALK == WIFI 
  Serial.println(F("WIFI_USED"));
  Wifi::init();
  Wifi::enableBackgroundPolling(trajectory);
  trajectory.setup();
  trajectory.stand(0);
#elif SEALK == RADIO
  Serial.println(F("RADIO_USED"));
  Radio::init();
#elif !BUILDING and !CALIBRATION
  Serial.println(F("BARE_VERSION_USED"));
  trajectory.setup();
#endif


}

// Calibration
#if CALIBRATION
//Serial.println(F("CALIBRATION"));
void loop() {
  static bool sent = false;
  Serial.println(F("BARE_VERSION_USED"));
  if (!sent) {
    Vectorf target = default_position;
    Vectorf offset = { 0, 0, model.z_offset };
    target += offset;
    for (uint8_t i = 0; i < 4; i++) {
      legController.addPosition({ Order::POS, i, 10000, target });
      legController.addPosition({ Order::WAIT });
    }
    legController.process_orders();
    sent = true;
  }
  delay(1000);
}
#elif BUILDING

void loop() {
  legController.building_pos();
}

#else

// Marche
void loop() {
  Serial.println("LOOP");
  
  trajectory.reset();  //Reset counter to 0

#if SEALK == WIFI 
  Serial.println("WIFI PROCESS");
  while(Wifi::process(trajectory))   body.process(trajectory);
//;
#elif SEALK == RADIO
  while(Radio::process(trajectory, body));
#endif
  Serial.println("Body process");
  body.process(trajectory);
  legController.process_orders();
//  while (1);
}
#endif

/* //Mouvement
   void loop()
   {

   for (int i = 0; i < 4; i++) {
   legController.addPosition({Order::POS, i, 1000, {100, 80, 15}});
   }

   float speed = 200;
   legController.addPosition({Order::POS, 0, speed, {140, 10, -27}});
   legController.addPosition({Order::WAIT});
   legController.addPosition({Order::POS, 0, speed, {90, 10, -27}});
   legController.addPosition({Order::WAIT});
   legController.addPosition({Order::POS, 0, speed, {90, 80, -27}});
   legController.addPosition({Order::WAIT});

   legController.process_orders();
   delay(1000);
   }

*/