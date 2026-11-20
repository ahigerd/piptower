#ifndef PIP_MESH_H
#define PIP_MESH_H

#include <string>
#include <vector>
#include "geometry.h"
#include "glbuffer.h"
#include "tiny_obj_loader.h"

namespace Pip {
using MeshAttrib = tinyobj::basic_attrib_t<>;
using MeshShape = tinyobj::basic_shape_t<>;
using Material = tinyobj::material_t;
}

class BoundShader;

class Mesh
{
public:
  static Mesh* loadCached(const std::string& path);

  Mesh();
  Mesh(const Mesh&) = default;
  Mesh(Mesh&&) = default;

  Mesh& operator=(const Mesh&) = default;
  Mesh& operator=(Mesh&&) = default;

  operator bool() const;

  bool load(const std::string& path);
  void draw(BoundShader* shader, const std::string& vertexAttr, const std::string& normAttr = std::string());

  Pip::AABB aabb() const;

private:
  std::vector<Pip::Material> mats;

  struct MeshBuffers {
    GLBuffer<Vector3> vertices;
    GLBuffer<Vector3> normals;
  };
  std::map<int /* materialID */, MeshBuffers> meshes;

  mutable Pip::AABB cachedAabb;
};

#endif
