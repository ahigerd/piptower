#include "rig.h"
#include "glshader.h"
#include "meshrenderer.h"
#include "scene.h"

class RigOutlineRenderer : public MeshRenderer
{
public:
  RigOutlineRenderer(Rig* rig) : MeshRenderer(rig, nullptr) {}

  Pip::RectF screenRect() const override
  {
    Rig* rig = static_cast<Rig*>(entity);
    Pip::RectF result;
    for (const auto& bone : rig->bones()) {
      MeshRenderer* mr = static_cast<MeshRenderer*>(bone->component<Renderer>());
      result.unite(mr->screenRect());
    }
    return result;
  }

  void onRender(Scene*, BoundShader*) override
  {
    // Outline renderer doesn't participate in non-outline passes
    return;
  }

  void onRenderOutline(Scene* scene, BoundShader* shader) override
  {
    MeshRenderer::onRenderOutline(scene, shader);
  }
};

Rig::Rig(const std::string& rigPath)
: Rig(RigData::loadCached(rigPath))
{
  // forwarded constructor only
}

Rig::Rig(RigData* data)
: data(data)
{
  if (!data || !*data)
    return;

  for (const auto& [name, _] : data->bones) {
    std::unique_ptr<Entity> bone(new Entity());
    bone->setParent(this);
    m_bones[name] = std::move(bone);
  }

  for (const auto& [name, boneInfo] : data->bones) {
    Entity* child = m_bones[name].get();
    if (boneInfo.parent.empty() || !m_bones.contains(boneInfo.parent)) {
      child->transform.parent = transform.handle();
      child->transform.position = boneInfo.origin;
    } else {
      const RigData::Bone& parentInfo = data->bones.at(boneInfo.parent);
      child->transform.parent = m_bones[boneInfo.parent]->transform.handle();
      child->transform.position = boneInfo.origin - parentInfo.origin;
    }
  }

  outline = new RigOutlineRenderer(this);
}

Rig::~Rig()
{
  // no-op
}

// Virtual method so subclasses can replace the renderer class
MeshRenderer* Rig::createMeshRenderer(Entity* bone, Mesh* mesh)
{
  return new MeshRenderer(bone, mesh);
}

void Rig::start(Scene* scene)
{
  for (auto& [name, child] : m_bones) {
    MeshRenderer* mr = createMeshRenderer(child.get(), data->mesh);
    mr->shapeName = name;
    mr->origin = data->bones[name].origin;
    scene->add(child.get());
  }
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

void Rig::play(const std::string& animName, float speed)
{
  if (!data)
    return;

  auto iter = data->animations.find(animName);
  if (iter == data->animations.end()) {
    currentAnim = nullptr;
    return;
  }

  if (currentAnim == &iter->second) {
    return;
  }

  currentAnim = &iter->second;
  animSpeed = speed;
  animTime = 0.f;
  updateAnimation(0.f);
}

void Rig::setPose(const std::string& animName)
{
  if (!data)
    return;

  auto iter = data->animations.find(animName);
  if (iter == data->animations.end()) {
    currentAnim = nullptr;
    return;
  }
  currentAnim = &iter->second;
  animSpeed = 1.f;
  animTime = currentAnim->duration();
  updateAnimation(animTime);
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

void Rig::updateAnimation(float deltaTime)
{
  if (!currentAnim || currentAnim->keyframes.empty())
    return;

  animTime += deltaTime * std::abs(animSpeed);

  const auto& frames = currentAnim->keyframes;
  float duration = currentAnim->duration();

  if (duration <= 0.f) {
    animTime = 0.f;
  } else if (currentAnim->loop) {
    while (animTime > duration) {
      animTime -= duration;
    }
  } else if (animTime >= duration) {
    animTime = duration;
  } else if (animTime < 0.f) {
    animTime = 0.f;
  }

  float t = animSpeed < 0 ? duration - animTime : animTime;
  for (auto& [bone, child] : m_bones) {
    const RigData::Keyframe* prev = nullptr;
    const RigData::Keyframe* next = nullptr;

    for (const auto& frame : frames) {
      if (!frame.rotations.contains(bone))
        continue;

      if (frame.time <= t) {
        prev = &frame;
      } else {
        next = &frame;
        break;
      }
    }

    Vector4 before = prev ? prev->rotations.at(bone) : Vector4::identity();
    if (next) {
      Vector4 after = next->rotations.at(bone);
      float start = prev ? prev->time : 0.f;
      float v = (t - start) / (next->time - start);
      child->transform.orientation = Transform::slerp(v, before, after);
    } else {
      child->transform.orientation = before;
    }
  }

  if (!currentAnim->loop && animTime >= duration) {
    std::string name = currentAnimationName();
    currentAnim = nullptr;
    onAnimationComplete(name);
  }
}

void Rig::onAnimationComplete(const std::string&)
{
  // default implementation does nothing
}

Pip::AABB Rig::aabb() const
{
  Pip::AABB result;
  for (const auto& [_, bone] : m_bones) {
    MeshRenderer* mr = static_cast<MeshRenderer*>(bone->component<Renderer>());
    result.unite(mr->aabb());
  }
  return result;
}

Pip::AABB Rig::tightAABB() const
{
  Pip::AABB result;
  for (const auto& [bone, child] : m_bones) {
    MeshRenderer* mr = static_cast<MeshRenderer*>(child->component<Renderer>());
    result.unite(mr->mesh->tightAABB(bone, child->transform.matrix(mr->origin)));
  }
  return result;
}

void Rig::setOutline(float width, const Vector4& color)
{
  BoundShader* shader = nullptr;
  if (width > 0) {
    shader = GLShader::loadCached("outline")->bind();
  }
  if (color.w() >= 0)
    outline->outlineColor = color;
  outline->outlineWidth = width;
  if (width > 0 && !outline->outlineShader)
    outline->outlineShader = shader;
}
