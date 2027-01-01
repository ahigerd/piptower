#include "pipsystem.h"
#include "scenes/battlescene.h"
#include "scenes/mapscene.h"

int main(int argc, char** argv) {
#ifdef __EMSCRIPTEN__
  struct Context {
    PipSystem sys;

    BattleScene battle;
    MapScene map;
  };

  Context* ctx = new Context;
  PipSystem& sys = ctx->sys;
  BattleScene& battle = ctx->battle;
  MapScene& map = ctx->map;
#else
  PipSystem sys;

  BattleScene battle;
  MapScene map;
#endif

  if (argc > 1) {
    sys.setCurrentScene(&battle);
  } else {
    sys.setCurrentScene(&map);
  }
  return sys.exec();
}
