#ifndef PIP_RIGWRITER_H
#define PIP_RIGWRITER_H

#include "ecs/rig.h"
#include "ecs/rigbone.h"
#include <iostream>

class RigWriter
{
public:
  RigWriter(Rig* rig);

  std::string modelFile;

  void write(const std::string& path);
  void write(std::ostream& stream);

private:
  void writeBone(RigBone* bone);
  void writeAnimation(const std::string& name, const RigData::Animation& anim);
  void writePose(const std::string& name, const RigData::Pose& pose);

  Rig* rig;
  std::unique_ptr<std::ostream> fileOwner;
  std::ostream* filePtr;

  inline std::ostream& file() { return *filePtr; }
};

#endif
