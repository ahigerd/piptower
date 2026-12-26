#include "pipsystem.h"
#include "keyboardlistener.h"
#include "ecs/meshrenderer.h"
#include "ecs/rig.h"
#include "hud/label.h"
#include "event.h"
#include "scene.h"
#include "filebrowser.h"
#include "viewaxes.h"
#include "inputdialog.h"
#include "rigwriter.h"
#include "hud/boxlayout.h"
#include "menu.h"
#include <cmath>

class RigPreviewer : public Entity, public MouseButtonListener, public MouseMoveListener, public KeyboardListener
{
public:
  RigPreviewer(const std::string& path)
  : rigPath(path), viewAxes(this), poseLayout(false, this), poseMenu("Pose", &poseLayout), savePoseButton("Save Pose", &poseLayout),
    newPoseButton("New Pose", &poseLayout), saveRigButton("Save Rig", &poseLayout), inputDlg("New Pose", this), originHighlight(this),
    rig(this, path), pointLabel("", this)
  {
    pointLabel.setBounds({ 0, 0, 400, 18 });
    viewAxes.resize(84, 84);
    viewAxes.setAnchor(HUDElement::Northeast);
    viewAxes.setCamera = [this](float y, float p) { setCamera(y, p); };

    poseMenu.isSelector = true;
    for (const auto& [pose, _] : rig.rigData()->poses) {
      poseMenu.addItem(pose);
    }
    poseMenu.onItemClicked = [this](const std::string& pose){ rig.tweenPose(pose, 0.25f); };

    savePoseButton.onClicked = { this, &RigPreviewer::onSavePoseClicked };
    newPoseButton.onClicked = { this, &RigPreviewer::onNewPoseClicked };
    saveRigButton.onClicked = { this, &RigPreviewer::saveRigFile };

    poseLayout.defaultAlign = HUDElement::East;
    poseLayout.setAnchor(HUDElement::Southeast);
    poseLayout.addItem(&poseMenu);
    poseLayout.addItem(&savePoseButton);
    poseLayout.addItem(&newPoseButton);
    poseLayout.addItem(&saveRigButton);
  }

  std::string rigPath;

  ViewAxes viewAxes;
  BoxLayout poseLayout;
  Menu poseMenu;
  TextButton savePoseButton, newPoseButton, saveRigButton;
  InputDialog inputDlg;

  HUDElement originHighlight;
  Rig rig;
  Label pointLabel;
  Scene* scene;
  float cameraYaw = 0;
  float cameraPitch = 0;
  bool updateCenter = false;
  bool updateCamera = false;
  MeshRenderer* hovered = nullptr;

  Pip::PointF dragStart, dragOrigin, rotStart;
  Vector4 dragInitialOrientation;
  Vector3 center;

  void onNewPoseClicked()
  {
    inputDlg.setTitle("New Pose");
    inputDlg.onAccepted = { this, &RigPreviewer::savePose };
    inputDlg.open();
  }

  void onSavePoseClicked()
  {
    savePose(poseMenu.currentItem());
  }

  void saveRigFile()
  {
    RigWriter writer(&rig);
    writer.write(rigPath);
  }

  void savePose(const std::string& name)
  {
    if (!rig.rigData()->poses.count(name)) {
      poseMenu.addItem(name);
    }
    poseMenu.setCurrentItem(name);

    RigData::Pose pose;
    pose.name = name;
    for (const auto& bone : rig.bones()) {
      pose.rotations[bone->name] = bone->transform.orientation;
    }
    rig.rigData()->poses[name] = pose;
  }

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
  }

  void onHUDRender(Scene* scene)
  {
    if (!hovered)
      return;

    auto origin = hovered->entity->transform.globalPosition();
    auto pt = scene->worldPointToScreen(origin);

    Pip::Path path;
    path.rect({ -1, -1, 2, 2 });
    path.apply(pt);
    originHighlight.setStrokeStyle(nvgRGB(255, 255, 0));
    originHighlight.stroke();
  }

  void dragBone(const Pip::PointF& pos)
  {
    Vector2 v1({{ dragStart.x - dragOrigin.x, dragStart.y - dragOrigin.y }});
    Vector2 v2({{ pos.x - dragOrigin.x, pos.y - dragOrigin.y }});

    float angle = std::atan2(v1.x() * v2.y() - v1.y() * v2.x(), v1.x() * v2.x() + v1.y() * v2.y());
    Vector3 axis = scene->camera.forward();

    Transform* tf = &hovered->entity->transform;
    if (tf->parent) {
      axis.rotate(tf->parent->globalOrientation().inverted());
    }

    Vector4 q = Transform::fromAxisAngle(axis, angle);
    tf->orientation = q * dragInitialOrientation;
    tf->orientation.normalize();
  }

  void mouseDownEvent(Pip::MouseEvent* event) override
  {
    if (event->button == 1 && hovered) {
      dragStart = event->pos;
      auto origin = hovered->entity->transform.globalPosition();
      dragOrigin = scene->worldPointToScreen(origin);
      dragInitialOrientation = hovered->entity->transform.orientation;
    } else if (event->button == 2) {
      rotStart = event->pos;
    }
  }

  void mouseUpEvent(Pip::MouseEvent* event) override
  {
    // todo
  }

  void mouseMoveEvent(Pip::MouseEvent* event) override
  {
    if (event->buttons & 2) {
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
    if (event->buttons == 1 && hovered) {
      dragBone(event->pos);
      return;
    }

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
  PipSystem sys("Rig Tool");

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
