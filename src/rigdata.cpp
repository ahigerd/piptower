#include "rigdata.h"
#include "inifile.h"
#include "transform.h"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <map>
#include <memory>

static std::map<std::string, std::unique_ptr<RigData>> rigCache;

static Vector3 readVector(const IniSection& ini, const std::string& key)
{
  IniSection section = ini.section(key);
  return Vector3({{
    section.value<float>("x"),
    section.value<float>("y"),
    section.value<float>("z"),
  }});
}

RigData* RigData::loadCached(const std::string& path)
{
  auto iter = rigCache.find(path);
  if (iter != rigCache.end())
    return iter->second.get();

  auto rig = std::make_unique<RigData>();
  rig->load(path);

  RigData* result = rig.get();
  rigCache[path] = std::move(rig);
  return result;
}

float RigData::Animation::duration() const
{
  if (keyframes.empty())
    return 0.f;
  return keyframes.back().time;
}

RigData::operator bool() const
{
  return mesh && *mesh && !bones.empty();
}

bool RigData::load(const std::string& path)
{
  std::ifstream stream(path);
  return load(stream, path);
}

bool RigData::load(std::istream& stream, const std::string& path)
{
  bones.clear();
  animations.clear();

  IniFile ini(stream);

  std::string objPath = ini["model"];
  if (objPath.empty()) {
    std::cerr << "[ERR] No model in rig " << path << std::endl;
    return false;
  }

  std::size_t slashPos = path.rfind('/');
  if (slashPos != std::string::npos) {
    objPath = path.substr(0, slashPos + 1) + objPath;
  }

  mesh = Mesh::loadCached(objPath);
  if (!mesh || !*mesh)
    return false;

  for (const std::string& shapeName : mesh->shapeNames()) {
    IniSection shape = ini.section(shapeName);
    bones[shapeName] = Bone{
      .name = shapeName,
      .parent = shape["parent"],
      .origin = readVector(shape, "origin"),
    };
  }

  animations.clear();

  IniSection anims = ini.section("anim");

  for (const std::string& name : anims.sections()) {
    IniSection section = anims.section(name);
    Animation anim{
      .name = name,
      .loop = section.value<bool>("loop"),
    };

    for (const std::string& frameName : section.sections()) {
      IniSection frame = section.section(frameName);
      Keyframe kf{
        .time = std::stof(frameName),
      };

      for (const std::string& bone : frame.sections()) {
        if (!bones.contains(bone))
          continue;

        Vector3 deg = readVector(frame, bone);
        kf.rotations[bone] = Transform::fromEulerAngles(
          Pip::toRadians(deg.x()),
          Pip::toRadians(deg.y()),
          Pip::toRadians(deg.z())
        );
      }

      anim.keyframes.push_back(std::move(kf));
    }

    std::sort(anim.keyframes.begin(), anim.keyframes.end(),
      [](const Keyframe& a, const Keyframe& b) { return a.time < b.time; });

    // omitted keyframes mean the bone doesn't move, fill them in at load time
    std::map<std::string, Vector4> rots;
    for (const auto& [bone, _] : bones) {
      rots[bone] = Vector4::identity();
    }
    for (Keyframe& frame : anim.keyframes) {
      for (const auto& [bone, rot] : frame.rotations) {
        rots[bone] = rot;
      }
      frame.rotations = rots;
    }

    animations[name] = std::move(anim);
  }


  return true;
}

