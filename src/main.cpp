#include "pipsystem.h"
#include "scenes/battlescene.h"
#include "scenes/mapscene.h"

int main(int argc, char** argv) {
  PipSystem sys;

  BattleScene battle;
  MapScene map;
  if (argc < 2) {
    sys.setCurrentScene(&battle);
  } else {
    sys.setCurrentScene(&map);
  }

  return sys.exec();
}
