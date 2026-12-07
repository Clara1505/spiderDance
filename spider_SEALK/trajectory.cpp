#include "trajectory.h"

/*
  Trajectoire vide pour tester l'API Wi-Fi.
  En mode WIFI, setup() est execute au demarrage (puis stand(0) est ajoute
  par spider_SEALK.ino) : on n'y met donc aucun mouvement, les ordres
  viennent de l'ordinateur via /api/command.
*/

void Trajectory::setup() {
}