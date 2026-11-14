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

  return true;
}

void Mesh::draw()
{
  glDrawArrays(GL_TRIANGLES, 0, vertices.count());
}
