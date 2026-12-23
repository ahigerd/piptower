#ifndef PIP_RIGDATA_H
#define PIP_RIGDATA_H

#include "mesh.h"
#include <map>
#include <string>

class RigData
{
public:
  struct Bone
  {
    std::string name;
    std::string parent;
    Vector3 origin;
  };

  struct Pose
  {
    std::string name;
    std::map<std::string, Vector4> rotations;
  };

  struct Keyframe
  {
    float time = 0.f;
    float duration = 0.f;
    std::string pose;
  };

  struct Animation
  {
    std::string name;
    bool loop = false;
    std::vector<Keyframe> keyframes;

    float duration() const;
  };

  static RigData* loadCached(const std::string& path);

  RigData() = default;
  RigData(const RigData&) = default;
  RigData(RigData&&) = default;

  RigData& operator=(const RigData&) = default;
  RigData& operator=(RigData&&) = default;

  explicit operator bool() const;

  bool load(const std::string& path);
  bool load(std::istream& stream, const std::string& path = std::string());

  Mesh* mesh = nullptr;
  std::map<std::string, Bone> bones;
  std::map<std::string, Pose> poses;
  std::map<std::string, Animation> animations;
};

#endif
