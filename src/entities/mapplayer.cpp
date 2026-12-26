#include "mapplayer.h"
#include "event.h"
#include <GLFW/glfw3.h>

MapPlayer::MapPlayer()
: rig(this, "res/pip.rig"), dx(0), dy(0)
{
  // initializers only
}

void MapPlayer::keyPressEvent(Pip::KeyEvent* event)
{
  if (event->type != Pip::Event::KeyPress)
    return;
  bool wasMoving = (dx != 0 || dy != 0);
  switch (event->key) {
  case GLFW_KEY_UP:
    dy += 1;
    break;
  case GLFW_KEY_DOWN:
    dy -= 1;
    break;
  case GLFW_KEY_LEFT:
    dx -= 1;
    break;
  case GLFW_KEY_RIGHT:
    dx += 1;
    break;
  }
  if (!wasMoving)
    rig.play("walk", 1, 0.125f);
}

void MapPlayer::keyReleaseEvent(Pip::KeyEvent* event)
{
  switch (event->key) {
  case GLFW_KEY_UP:
    dy -= 1;
    break;
  case GLFW_KEY_DOWN:
    dy += 1;
    break;
  case GLFW_KEY_LEFT:
    dx += 1;
    break;
  case GLFW_KEY_RIGHT:
    dx -= 1;
    break;
  }
  if (dx == 0 && dy == 0)
    rig.play("idle", 1, 0.125f);
}

void MapPlayer::onUpdate(float deltaTime)
{
  if (dx == 0 && dy == 0)
    return;

  float theta = std::atan2(dx, -dy);

  transform.position.x() += std::sin(theta) * deltaTime * 4;
  transform.position.y() += std::cos(theta) * deltaTime * -4;
  transform.orientation = Transform::fromEulerAngles(0, theta, 0);
}
