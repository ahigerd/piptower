#include "pipsystem.h"
#include "keyboardlistener.h"
#include "ecs/meshrenderer.h"
#include "ecs/rig.h"
#include "event.h"
#include "scene.h"
#include "filebrowser.h"
#include "viewaxes.h"
#include "menu.h"

class RigPreviewer : public Entity, public MouseButtonListener, public MouseMoveListener, public KeyboardListener
{
public:
  RigPreviewer(const std::string& path)
  : viewAxes(this), animMenu("Animation", this), rig(this, path)
  {
    viewAxes.resize(84, 84);
    viewAxes.setAnchor(HUDElement::Northeast);
    viewAxes.setCamera = [this](float y, float p) { setCamera(y, p); };

    for (const auto& [anim, _] : rig.rigData()->animations) {
      animMenu.addItem(anim);
    }
    animMenu.onItemClicked = [this](const std::string& anim){ rig.play(anim, 1.f, 0.25f); };
    animMenu.setAnchor(HUDElement::Southeast);
  }

  ViewAxes viewAxes;
  Menu animMenu;

  Rig rig;
  Scene* scene;
  float cameraYaw = 0;
  float cameraPitch = 0;
  bool updateCenter = false;
  bool updateCamera = false;
  MeshRenderer* hovered = nullptr;

  Pip::PointF dragStart, dragOrigin, rotStart;
  Vector4 dragInitialOrientation;
  Vector3 center;

  void setCamera(float y, float p)
  {
    cameraYaw = y;
    cameraPitch = p;
    updateCamera = true;
  }

  void onStart(Scene* scene) override
  {
    updateCenter = true;
    updateCamera = true;
    this->scene = scene;
    PIP->pushKeyboard(this);
  }

  void onUpdate(float deltaTime) override
  {
    if (updateCenter) {
      center = rig.tightAABB().center();
      updateCenter = false;
    }
    if (updateCamera) {
      scene->camera.orientation = Transform::fromEulerAngles(-cameraPitch, -cameraYaw, 0);
      scene->camera.position = center - scene->camera.forward() * 10;
      updateCamera = false;
    }
    auto a = rig.tightAABB();
    float yOffset = transform.position.y() - a.y;
    transform.position.y() = yOffset - 0.1f; // shove it into the ground a bit intentionally
  }

  void mouseDownEvent(Pip::MouseEvent* event) override
  {
    rotStart = event->pos;
  }

  void mouseUpEvent(Pip::MouseEvent* event) override
  {
    // todo
  }

  void mouseMoveEvent(Pip::MouseEvent* event) override
  {
    if (!event->buttons)
      return;

    if (event->modifiers == 1) {
      float dy = event->pos.y - rotStart.y;
      cameraPitch += dy / 100.f;
    } else {
      float dx = event->pos.x - rotStart.x;
      cameraYaw += dx / 100.f;
    }
    updateCamera = true;
    rotStart = event->pos;
  }

  void keyPressEvent(Pip::KeyEvent* event) override
  {
    if (event->key == '-')
      scene->setViewScale(scene->viewScale() + 1);
    else if (event->key == '=')
      scene->setViewScale(scene->viewScale() - 1);
  }
};

int main(int argc, char** argv)
{
  PipSystem sys("Animation Preview");

  Scene scene;
  scene.lightDirection = {{ -0.5f, 1.5f, 1.f }};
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

