#include "pipsystem.h"
#include "ecs/meshrenderer.h"
#include "ecs/rig.h"
#include "event.h"
#include "label.h"
#include "scene.h"
#include "filebrowser.h"

class RigPreviewer : public Entity, public MouseButtonListener, public MouseMoveListener
{
public:
  RigPreviewer(const std::string& path)
  : rig(this, path), pointLabel("")
  {
    pointLabel.setParent(this);
    pointLabel.bounds = { 0, 0, 400, 18 };
  }

  Rig rig;
  Label pointLabel;
  Scene* scene;
  bool updateCamera = false;
  MeshRenderer* hovered = nullptr;

  void onStart(Scene* scene) override
  {
    updateCamera = true;
    this->scene = scene;
  }

  void onUpdate(float deltaTime) override
  {
    if (updateCamera) {
      auto aabb = rig.tightAABB();
      scene->camera.position = aabb.center() + Pip::vBack * 10;
      scene->camera.lookAt(aabb.center());
      updateCamera = false;
    }
  }

  void mouseMoveEvent(Pip::MouseEvent* event) override
  {
    Pip::Ray ray = scene->screenPointToRay(event->pos);
    Pip::Ray::Hit hit;
    RigBone* hitBone = nullptr;
    for (const auto& bone : rig.bones()) {
      if (!bone->meshRenderer)
        continue;
      auto candidate = bone->meshRenderer->raycast(ray);
      if (!candidate)
        continue;
      if (!hit || candidate.distance < hit.distance) {
        hit = candidate;
        hitBone = bone.get();
      }
    }
    if (hovered && (!hitBone || hovered != hitBone->meshRenderer.get())) {
      hovered->setOutline(0);
    }
    if (!hitBone) {
      pointLabel.text.clear();
      return;
    }
    hovered = hitBone->meshRenderer.get();
    std::string name = hitBone->meshRenderer->shapeName;
    hitBone->meshRenderer->setOutline(2, {{ 0, 1, 0, 1 }});
    pointLabel.text = std::format("{}\n({}, {}, {})", name, hit.point.x(), hit.point.y(), hit.point.z());
  }

  void leaveEvent(Pip::MouseEvent*) override
  {
    pointLabel.text = "";
    if (hovered) {
      hovered->setOutline(0);
      hovered = nullptr;
    }
  }
};

int main(int argc, char** argv)
{
  PipSystem sys("Rig Tool");

  Scene scene;
  std::unique_ptr<FileBrowser> b(new FileBrowser);
  std::unique_ptr<RigPreviewer> rig;

  bool hasFile = false;
  if (argc > 1) {
    std::filesystem::directory_entry entry(std::filesystem::canonical(argv[1]));
    if (entry.is_directory()) {
      b->setPath(entry.path());
    } else if (entry.is_regular_file()) {
      rig.reset(new RigPreviewer(entry.path()));
      scene.add(rig.get());
      hasFile = true;
    } else {
      std::cerr << "Unable to load " << argv[1] << std::endl;
    }
  }

  if (!hasFile) {
    b->setFilter(".rig");
    b->onFileSelected = [&](const std::filesystem::path& p) {
      b.release()->deleteLater();
      rig.reset(new RigPreviewer(p));
      scene.add(rig.get());
    };
    scene.add(b.get());
  }

  sys.setCurrentScene(&scene);

  return sys.exec();
}
