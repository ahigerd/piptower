#ifndef PIP_MESH_H
#define PIP_MESH_H

#include <map>
#include <ranges>
#include <string>
#include <vector>
#include "geometry.h"
#include "glbuffer.h"
#include "3rdparty/tiny_obj_loader.h"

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
  void draw(BoundShader* shader);
  void draw(const std::string& shape, BoundShader* shader);

  Pip::AABB aabb() const;
  Pip::AABB aabb(const std::string& shape) const;
  Pip::AABB tightAABB(const Matrix4& transform) const;
  Pip::AABB tightAABB(const std::string& shape, const Matrix4& transform) const;

  auto shapeNames() const {
    return shapes | std::views::keys;
  }

private:
  std::vector<Pip::Material> mats;

  struct MeshBuffers {
    GLBuffer<Vector3> vertices;
    GLBuffer<Vector3> normals;
    GLBuffer<Vector3> uv;
  };
  struct Shape {
    std::map<int /* materialID */, MeshBuffers> meshes;
    mutable Pip::AABB cachedAabb;
  };
  std::map<std::string, Shape> shapes;

  mutable Pip::AABB cachedAabb;

  Pip::AABB aabb(const Shape& shape) const;
  Pip::AABB tightAABB(const Shape& shape, const Matrix4& transform) const;
  void draw(Shape& shape, BoundShader* shader);
};

#endif
