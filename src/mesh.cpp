#include "mesh.h"
#include <iostream>

Mesh::Mesh()
{
}

bool Mesh::load(const std::string& path)
{
  tinyobj::OptLoadConfig config;
  config.triangulate = true;
  config.num_threads = -1;

  std::string warn, err;
  bool ok = tinyobj::LoadObjOpt(&attrib, &shapes, &mats, &warn, &err, path.c_str(), "res/", config);

  if (!warn.empty())
    std::cerr << "[WARN] " << path << ": " << warn << std::endl;

  if (!ok) {
    std::cerr << "[ERROR] " << path << ": " << err << std::endl;
    return false;
  }

  vertices = std::span(attrib.vertices.begin(), attrib.vertices.end());
  normals = std::span(attrib.normals.begin(), attrib.normals.end());

  int offset = 0;
  for (const auto& shape : shapes) {
    GLBuffer<GLuint> vertices(GLBufferBase::Element);
    GLBuffer<GLuint> normals(GLBufferBase::Element);
    int numFaces = shape.mesh.num_face_vertices.size();
    for (int f = 0; f < numFaces; f++) {
      int numIdx = shape.mesh.indices.size();
      for (int i = 0; i < numIdx; i++) {
        vertices.emplace_back(shape.mesh.indices[i].vertex_index);
        normals.emplace_back(shape.mesh.indices[i].normal_index);
      }
    }
    meshes.push_back(MeshBuffers());
    meshes.back().vertexIndexes = std::move(vertices);
    meshes.back().normalIndexes = std::move(normals);
  }

  return true;
}

void Mesh::draw()
{
  for (auto& mesh : meshes) {
    mesh.vertexIndexes.bind();
    glDrawElements(GL_TRIANGLES, mesh.vertexIndexes.count(), GL_UNSIGNED_INT, 0);
  }
}
