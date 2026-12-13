#ifndef PIP_RIG_H
#define PIP_RIG_H

#include "entity.h"
#include "meshrenderer.h"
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

  void onStart(Scene* scene) override;
  void onUpdate(float deltaTime) override;

  Mesh* mesh() const;
  Entity* bone(const std::string& name) const;
  BonesView bones() const;

  void play(const std::string& animName, float speed = 1.f);
  void setPose(const std::string& animName);
  void stop();
  void reset();
  bool isPlaying() const;
  float animationTime() const { return animTime; }
  std::string currentAnimationName() const;

  Pip::AABB aabb() const;
  Pip::AABB tightAABB() const;

  std::function<void(const std::string&)> onAnimationComplete;

protected:
  void updateAnimation(float deltaTime);

private:
  std::function<void(RigBone*)> initBoneRenderer;
  RigData* data = nullptr;
  BonesMap m_bones;

  const RigData::Animation* currentAnim = nullptr;
  float animTime = 0.f;
  float animSpeed = 1.f;
};

#endif
