#include "rig.h"
#include "meshrenderer.h"
#include "rigbone.h"
#include "scene.h"

Rig::Rig(Entity* entity, const std::string& rigPath)
: Rig(entity, RigData::loadCached(rigPath))
{
  // forwarded constructor only
}

Rig::Rig(Entity* entity, RigData* data)
: Component(entity), data(data)
{
  if (!data || !*data)
    return;

  for (const auto& [name, _] : data->bones) {
    m_bones[name].reset(new RigBone(this, name));
  }

  for (const auto& [name, boneInfo] : data->bones) {
    RigBone* child = m_bones[name].get();
    if (boneInfo.parent.empty() || !m_bones.contains(boneInfo.parent)) {
      child->transform.parent = entity->transform.handle();
      child->transform.position = boneInfo.origin;
    } else {
      const RigData::Bone& parentInfo = data->bones.at(boneInfo.parent);
      child->transform.parent = m_bones[boneInfo.parent]->transform.handle();
      child->transform.position = boneInfo.origin - parentInfo.origin;
    }
  }
}

Rig::~Rig()
{
  // no-op
}

void Rig::onUpdate(float deltaTime)
{
  updateAnimation(deltaTime);
}

Mesh* Rig::mesh() const
{
  if (!data)
    return nullptr;
  return data->mesh;
}

Entity* Rig::bone(const std::string& name) const
{
  auto iter = m_bones.find(name);
  if (iter == m_bones.end())
    return nullptr;
  return iter->second.get();
}

Rig::BonesView Rig::bones() const
{
  return m_bones | std::views::values;
}

void Rig::play(const std::string& animName, float speed, float tweenStart)
{
  if (!data)
    return;

  auto iter = data->animations.find(animName);
  if (iter == data->animations.end()) {
    currentAnim = nullptr;
    return;
  }

  if (currentAnim == &iter->second) {
    animSpeed = speed;
    return;
  }

  tweenPose(iter->second.keyframes[0].pose, tweenStart);
  currentAnim = &iter->second;
  animSpeed = speed;
  if (tweenStart > 0) {
    animKeyframe = -1;
  } else {
    animKeyframe = 0;
    tweenTime = iter->second.keyframes[0].duration;
  }
}

void Rig::setPose(const std::string& poseName)
{
  tweenPose(poseName, -1);
}

void Rig::tweenPose(const std::string& poseName, float time)
{
  if (!data)
    return;

  currentAnim = nullptr;
  animSpeed = 1.f;
  totalAnimTime = 0;
  animTime = 0;
  animKeyframe = time <= 0 ? 1 : 0;
  tweenTime = time;

  auto iter = data->poses.find(poseName);
  if (iter == data->poses.end()) {
    std::cerr << "[WARN] Pose " << poseName << " not found" << std::endl;
    targetPose = previousPose;
    return;
  }
  if (time > 0) {
    previousPose.name = targetPose.name;
    targetPose = iter->second;
    for (auto& [bone, child] : m_bones) {
      previousPose.rotations[bone] = child->transform.orientation;
    }
  } else {
    previousPose = iter->second;
    targetPose = iter->second;
    for (auto& [bone, child] : m_bones) {
      child->transform.orientation = targetPose.rotations.at(bone);
    }
  }
}

void Rig::stop()
{
  currentAnim = nullptr;
}

void Rig::reset()
{
  stop();
  animTime = 0.f;
  for (auto& child : bones()) {
    child->transform.orientation = Vector4::identity();
  }
}

bool Rig::isPlaying() const
{
  return currentAnim != nullptr;
}

std::string Rig::currentAnimationName() const
{
  return currentAnim ? currentAnim->name : std::string();
}

std::string Rig::currentPoseName() const
{
  return previousPose.name;
}

void Rig::updateAnimation(float deltaTime)
{
  int numKeyframes = currentAnim ? currentAnim->keyframes.size() + 1 : 0;
  bool hasAnim = currentAnim && !currentAnim->keyframes.empty();
  if (animKeyframe > numKeyframes) {
    return;
  }

  float step = deltaTime * std::abs(animSpeed);
  totalAnimTime += step;
  animTime += step;
  if (animTime >= tweenTime) {
    animTime -= tweenTime;
    ++animKeyframe;
    previousPose = targetPose;
    for (auto& [bone, child] : m_bones) {
      auto iter = targetPose.rotations.find(bone);
      child->transform.orientation = (iter == targetPose.rotations.end()) ? Vector4::identity() : iter->second;
    }
    if (onTweenComplete)
      onTweenComplete(targetPose.name);

    if (!hasAnim) {
      // just tweening
      animKeyframe = 1;
      currentAnim = nullptr;
      return;
    } else {
      if (animKeyframe >= currentAnim->keyframes.size()) {
        // animation finished
        animKeyframe = 0;
        if (!currentAnim->loop) {
          std::string animName = currentAnimationName();
          currentAnim = nullptr;
          if (onAnimationComplete)
            onAnimationComplete(animName);
          return;
        }
      }
      const auto& keyframe = currentAnim->keyframes[animKeyframe];
      targetPose = data->poses[keyframe.pose];
      tweenTime = keyframe.duration;
    }
  }

  for (auto& [bone, child] : m_bones) {
    auto iter = previousPose.rotations.find(bone);
    Vector4 before = iter == previousPose.rotations.end() ? Vector4::identity() : iter->second;
    iter = targetPose.rotations.find(bone);
    Vector4 after = iter == targetPose.rotations.end() ? before : iter->second;
    if (tweenTime <= 0) {
      child->transform.orientation = after;
    } else {
      float v = animTime / tweenTime;
      child->transform.orientation = Transform::slerp(v, before, after);
    }
  }
}

Pip::AABB Rig::aabb() const
{
  Pip::AABB result;
  for (const auto& [_, bone] : m_bones) {
    if (!bone->meshRenderer)
      continue;
    result.unite(bone->meshRenderer->aabb());
  }
  return result;
}

Pip::AABB Rig::tightAABB() const
{
  Pip::AABB result;
  for (const auto& [bone, child] : m_bones) {
    MeshRenderer* mr = child->meshRenderer.get();
    if (!mr || !mr->mesh) {
      continue;
    }
    result.unite(mr->mesh->tightAABB(bone, child->transform.matrix(mr->origin)));
  }
  return result;
}
