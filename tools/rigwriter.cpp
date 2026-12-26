#include "rigwriter.h"
#include "inifile.h"
#include <filesystem>
#include <fstream>

RigWriter::RigWriter(Rig* rig)
: rig(rig)
{
  // initializers only
}

void RigWriter::write(const std::string& path)
{
  if (modelFile.empty()) {
    IniFile ini(path);
    modelFile = ini.value("model");
  }

  try {
    std::filesystem::copy_file(path, path + ".bak", std::filesystem::copy_options::overwrite_existing);
  } catch (std::filesystem::filesystem_error&) {
    std::cerr << "[WARN] Could not create backup file: " << path << ".bak" << std::endl;
  }
  fileOwner.reset(new std::ofstream(path, std::ios::out | std::ios::trunc));
  if (!*fileOwner) {
    std::cerr << "[ERROR] Could not open for writing: " << path << std::endl;
  } else {
    write(*fileOwner);
  }
  fileOwner.reset();
}

void RigWriter::write(std::ostream& stream)
{
  filePtr = &stream;

  file() << "model=" << modelFile << std::endl;

  for (const auto& bone : rig->bones()) {
    writeBone(bone.get());
  }

  for (const auto& [poseName, pose] : rig->rigData()->poses) {
    writePose(poseName, pose);
  }

  for (const auto& [animName, anim] : rig->rigData()->animations) {
    writeAnimation(animName, anim);
  }
}

void RigWriter::writeBone(RigBone* bone)
{
  auto& f = file();
  f << std::endl;
  f << "[" << bone->name << "]" << std::endl;
  auto boneData = rig->rigData()->bones.find(bone->name);
  if (bone->transform.parent) {
    if (boneData != rig->rigData()->bones.end() && !boneData->second.parent.empty()) {
      f << "parent=" << boneData->second.parent << std::endl;
    }
  }
  auto position = boneData->second.origin;
  f << "origin/x=" << position.x() << std::endl;
  f << "origin/y=" << position.y() << std::endl;
  f << "origin/z=" << position.z() << std::endl;
}

void RigWriter::writeAnimation(const std::string& name, const RigData::Animation& anim)
{
  auto& f = file();
  f << std::endl;
  f << "[anim/" << name << "]" << std::endl;
  f << "loop=" << (anim.loop ? "1" : "0") << std::endl;

  for (const auto& keyframe : anim.keyframes) {
    f << "keyframe/" << keyframe.time << "=" << keyframe.pose << std::endl;
  }
}

void RigWriter::writePose(const std::string& name, const RigData::Pose& pose)
{
  auto& f = file();
  f << std::endl;
  f << "[pose/" << name << "]" << std::endl;
  if (pose.rotations.empty()) {
    // Idle pose. Stub out the first top-level bone just so it can load.
    for (const auto& [boneName, bone] : rig->rigData()->bones) {
      if (bone.parent.empty()) {
        f << boneName << "/z=0" << std::endl;
        return;
      }
    }
    return;
  }
  for (const auto& [bone, rot] : pose.rotations) {
    auto [x, y, z] = Transform::toEulerAngles(rot);
    bool zeroish = std::abs(x) <= 1e-7 && std::abs(y) <= 1e-7 && std::abs(z) <= 1e-7;
    if (std::abs(x) > 1e-7)
      f << bone << "/x=" << Pip::toDegrees(x) << std::endl;
    if (std::abs(y) > 1e-7)
      f << bone << "/y=" << Pip::toDegrees(y) << std::endl;
    if (zeroish || std::abs(z) > 1e-7)
      f << bone << "/z=" << Pip::toDegrees(z) << std::endl;
  }
}
