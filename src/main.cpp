#include "pipsystem.h"
#include "scene.h"
#include "entities/battlefield.h"
#include "entities/dicehand.h"
#include "entities/diesper.h"

int main() {
  PipSystem sys;

  Scene scene;
  Battlefield b;
  DiceHand dh(&scene);
  Diesper d;
  scene.add(&b);
  scene.add(&dh);
  scene.add(&d);
  sys.setCurrentScene(&scene);

  return sys.exec();
}
