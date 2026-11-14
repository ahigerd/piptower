#ifndef PIP_MESH_H
#define PIP_MESH_H

#include <string>
#include <vector>
#include "glbuffer.h"
#include "tiny_obj_loader.h"

namespace Pip {
using MeshAttrib = tinyobj::basic_attrib_t<>;
using MeshShape = tinyobj::basic_shape_t<>;
using Material = tinyobj::material_t;
}

class Mesh
{
public:
  Mesh();
  Mesh(const Mesh&) = default;
  Mesh(Mesh&&) = default;

  Mesh& operator=(const Mesh&) = default;
  Mesh& operator=(Mesh&&) = default;

  bool load(const std::string& path);
  // must already have set up the VAO
  void draw();

  GLSpanBuffer<GLfloat, 3> vertices;
  GLSpanBuffer<GLfloat, 3> normals;

private:
  Pip::MeshAttrib attrib;
  std::vector<Pip::MeshShape> shapes;
  std::vector<Pip::Material> mats;

  struct MeshBuffers {
    GLBuffer<GLuint> vertexIndexes;
    GLBuffer<GLuint> normalIndexes;
  };
  std::vector<MeshBuffers> meshes;
};

#endif
