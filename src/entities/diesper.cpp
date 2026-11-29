#include "diesper.h"

Diesper::Diesper()
: Rig("res/diesper.rig"), totalTime(0), unfolded(false)
{
  transform.position = Vector3({{ 0, 1, -11.5 }});
}

void Diesper::start(Scene* scene)
{
  Rig::start(scene);
}


void Diesper::update(float deltaTime)
{
  totalTime += deltaTime;
  if (totalTime > 1 && !unfolded) {
    play("unfold");
    unfolded = true;
  } else if (totalTime > 2 && !isPlaying()) {
    play("walk");
  }

  updateAnimation(deltaTime);
}
