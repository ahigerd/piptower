#include "mapplayer.h"
#include "event.h"
#include "map.h"
#include <GLFW/glfw3.h>

MapPlayer::MapPlayer(Map* map)
: rig(this, "res/pip.rig"), dx(0), dy(0), speed(2.0f), turnTime(0), map(map)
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
  case GLFW_KEY_W:
    dy += 1;
    break;
  case GLFW_KEY_DOWN:
  case GLFW_KEY_S:
    dy -= 1;
    break;
  case GLFW_KEY_LEFT:
  case GLFW_KEY_A:
    dx -= 1;
    break;
  case GLFW_KEY_RIGHT:
  case GLFW_KEY_D:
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
  case GLFW_KEY_W:
    dy -= 1;
    break;
  case GLFW_KEY_DOWN:
  case GLFW_KEY_S:
    dy += 1;
    break;
  case GLFW_KEY_LEFT:
  case GLFW_KEY_A:
    dx += 1;
    break;
  case GLFW_KEY_RIGHT:
  case GLFW_KEY_D:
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

static int sgn(float v)
{
  if (v < 0)
    return -1;
  if (v > 0)
    return 1;
  return 0;
}

bool MapPlayer::checkMove(float dx, float dy) const
{
  auto [x, _, y] = transform.position;
  float px = x / 4 + dx * 0.05f;
  float py = y / 4 + dy * 0.05f;
  if (!map->isWalkable(px - .1f, py - .1f))
    return false;
  if (!map->isWalkable(px - .1f, py + .1f))
    return false;
  if (!map->isWalkable(px + .1f, py + .1f))
    return false;
  if (!map->isWalkable(px + .1f, py - .1f))
    return false;
  return true;
}

void MapPlayer::onUpdate(float deltaTime)
{
  if (dx != 0 || dy != 0) {
    turnAngle = std::atan2(dx, -dy);
    float ldx = dx;
    float ldy = -dy;
    if (!checkMove(ldx, 0)) {
      ldx = 0;
    }
    if (!checkMove(0, ldy)) {
      ldy = 0;
    }
    if (ldx != 0 || ldy != 0) {
      constexpr float stepSpeed = 2.3f;
      float moveAngle = std::atan2(ldx, ldy);
      float ndx = std::sin(moveAngle);
      float ndy = std::cos(moveAngle);
      transform.position.x() = transform.position.x() + ndx * deltaTime * stepSpeed * speed;
      transform.position.z() = transform.position.z() + ndy * deltaTime * stepSpeed * speed;
    }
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
