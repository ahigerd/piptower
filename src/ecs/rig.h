#ifndef PIP_RIG_H
#define PIP_RIG_H

#include "entity.h"
#include "rigbone.h"
#include "rigdata.h"
#include <functional>
#include <map>
#include <ranges>
#include <string>

class RigOutlineRenderer;

class Rig : public Component<Rig>
{
  friend class RigBone;
public:
  using BonesMap = std::map<std::string, std::unique_ptr<RigBone>>;
  using BonesView = std::ranges::values_view<std::views::all_t<const BonesMap&>>;

  Rig(Entity* entity, const std::string& rigPath);
  Rig(Entity* entity, RigData* data);
  virtual ~Rig();

  void onUpdate(float deltaTime) override;

  Mesh* mesh() const;
  Entity* bone(const std::string& name) const;
  BonesView bones() const;
  inline RigData* rigData() const { return data; }

  void play(const std::string& animName, float speed = 1.f, float tweenStart = -1.f);
  void setPose(const std::string& poseName);
  void tweenPose(const std::string& poseName, float time);
  void stop();
  void reset();
  bool isPlaying() const;
  float animationTime() const { return totalAnimTime; }
  std::string currentAnimationName() const;
  std::string currentPoseName() const;

  Pip::AABB aabb() const;
  Pip::AABB tightAABB() const;

  std::function<void(const std::string&)> onTweenComplete;
  std::function<void(const std::string&)> onAnimationComplete;

protected:
  void updateAnimation(float deltaTime);

private:
  RigData* data = nullptr;
  BonesMap m_bones;

  RigData::Pose previousPose;
  RigData::Pose targetPose;
  const RigData::Animation* currentAnim = nullptr;
  int animKeyframe = 0;
  float totalAnimTime = 0.f;
  float animTime = 0.f;
  float animSpeed = 1.f;
  float tweenTime = 0.f;
};

#endif
