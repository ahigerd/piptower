#include "test.h"
#include "rigwriter.h"
#include <format>
#include <sstream>

TEST(RigWriterBasics)
{
  Entity e;
  Rig rig(&e, "res/diesper.rig");

  RigWriter rw(&rig);
  rw.modelFile = "diesper.obj";

  std::ostringstream ss;
  rw.write(ss);

  std::istringstream iss(ss.str());
  RigData rd;
  assert(rd.load(iss, "res/diesper.rig"));

  for (const auto& [name, bone] : rig.rigData()->bones) {
    const auto& bone2 = rd.bones[name];
    expect(bone.name == bone2.name);
    expect(bone.parent == bone2.parent);
    expect((bone.origin - bone2.origin).lengthSquared() < 1e-8);
  }

  for (const auto& [name, anim] : rig.rigData()->animations) {
    const auto& anim2 = rd.animations[name];
    expect(anim.name == anim2.name);
    expect(anim.loop == anim2.loop);
    assert(anim.keyframes.size() == anim2.keyframes.size());
    for (int i = 0; i < anim.keyframes.size(); i++) {
      const auto& kf = anim.keyframes[i];
      const auto& kf2 = anim2.keyframes[i];
      expect(std::abs(kf.time - kf2.time) < 1e-8);
      for (const auto& [boneName, rot] : kf.rotations) {
        if (kf2.rotations.find(boneName) == kf2.rotations.end()) {
          expect(false, std::format("{} not found in {}/{}", boneName, name, kf2.time));
        } else {
          const auto& rot2 = kf2.rotations.at(boneName);
          expect((rot - rot2).lengthSquared() < 1e-8 || (rot + rot2).lengthSquared() < 1e-8);
        }
      }
    }
  }
}
