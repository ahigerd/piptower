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
using MaterialSet = std::vector<Material>;
}

class GLShader;

class Mesh
{
public:
  static Mesh* loadCached(const std::string& path);

  Mesh() = default;
  Mesh(const Mesh&) = default;
  Mesh(Mesh&&) = default;

  Mesh& operator=(const Mesh&) = default;
  Mesh& operator=(Mesh&&) = default;

  explicit operator bool() const;

  bool load(const std::string& path);
  void draw(GLShader* shader);
  void draw(const std::string& shape, GLShader* shader);
  void draw(GLShader* shader, const Pip::MaterialSet* material);
  void draw(const std::string& shape, GLShader* shader, const Pip::MaterialSet* material);

  Pip::AABB aabb() const;
  Pip::AABB aabb(const std::string& shape) const;
  Pip::AABB tightAABB(const Matrix4& transform) const;
  Pip::AABB tightAABB(const std::string& shape, const Matrix4& transform) const;

  Pip::Ray::Hit raycast(const Pip::Ray& ray, const std::string& shapeName = std::string()) const;

  auto shapeNames() const { return shapes | std::views::keys; }

  inline const Pip::MaterialSet& materials() const { return mats; }

private:
  Pip::MaterialSet mats;

  struct MeshBuffers {
    ~MeshBuffers();

    GLBuffer<Vector3> vertices;
    GLBuffer<Vector3> normals;
    GLBuffer<Vector2> uv;
    GLBuffer<Vector4> tangents;
    std::uint32_t vao = 0;

    void fillTangents();
    bool bind(GLShader* shader);
  };
  struct Shape {
    std::map<int /* materialID */, MeshBuffers> meshes;
    mutable Pip::AABB cachedAabb;
  };
  std::map<std::string, Shape> shapes;

  mutable Pip::AABB cachedAabb;

  Pip::AABB aabb(const Shape& shape) const;
  Pip::AABB tightAABB(const Shape& shape, const Matrix4& transform) const;
  void draw(Shape& shape, GLShader* shader, const Pip::MaterialSet* mats);
};

#endif
