#include "mapplayer.h"
#include "event.h"
#include <GLFW/glfw3.h>

MapPlayer::MapPlayer()
: rig(this, "res/pip.rig"), dx(0), dy(0), speed(1.25f), turnTime(0)
{
  transform.scale = {{ 0.5, 0.5, 0.5 }};
  rig.onTweenComplete = { this, &MapPlayer::onTweenComplete };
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
  default:
    return;
  }
  if (rig.currentAnimationName() != "walk")
    rig.play("walk", speed, 0.125f);
  turnTime = 0.1f;
  turnStart = transform.orientation;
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
  if (dx == 0 && dy == 0) {
    rig.play("idle", 1, 0.125f);
  } else {
    turnTime = 0.1f;
    turnStart = transform.orientation;
  }
}

void MapPlayer::onUpdate(float deltaTime)
{
  if (dx != 0 || dy != 0) {
    constexpr float stepSpeed = 2.3f;
    turnAngle = std::atan2(dx, -dy);
    transform.position.x() += std::sin(turnAngle) * deltaTime * stepSpeed * speed;
    transform.position.z() += std::cos(turnAngle) * deltaTime * stepSpeed * speed;
  }

  Vector4 rot = Transform::fromEulerAngles(0, turnAngle, 0);
  if (turnTime > 0) {
    turnTime -= deltaTime;
    transform.orientation = Transform::slerp(1 - 8 * turnTime, turnStart, rot);
  } else {
    transform.orientation = rot;
  }
}

void MapPlayer::onTweenComplete(const std::string& pose)
{
  if (pose == "walk1" || pose == "walk3") {
    // trigger step sound effect
  }
}
