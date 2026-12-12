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

class Rig : public Entity
{
  friend class RigBone;
public:
  using BonesMap = std::map<std::string, std::unique_ptr<RigBone>>;
  using BonesView = std::ranges::values_view<std::views::all_t<const BonesMap&>>;

  Rig(const std::string& rigPath);
  Rig(RigData* data);
  virtual ~Rig();

  void start(Scene* scene) override;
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

  void setOutline(float width, const Vector4& color = Vector4({{ 0, 0, 0, -1 }}));

protected:
  void updateAnimation(float deltaTime);

  virtual void onAnimationComplete(const std::string& name);

private:
  std::function<void(RigBone*)> initBoneRenderer;
  RigData* data = nullptr;
  std::unique_ptr<RigOutlineRenderer> outline;
  BonesMap m_bones;

  const RigData::Animation* currentAnim = nullptr;
  float animTime = 0.f;
  float animSpeed = 1.f;
};

#endif
