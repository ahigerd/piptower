#include "mesh.h"
#include "glshader.h"
#include <iostream>
#include <map>
#include <memory>

static std::map<std::string, std::unique_ptr<Mesh>> meshCache;

Mesh* Mesh::loadCached(const std::string& path)
{
  auto iter = meshCache.find(path);
  if (iter != meshCache.end())
    return iter->second.get();

  auto mesh = std::make_unique<Mesh>();
  mesh->load(path);

  Mesh* result = mesh.get();
  meshCache[path] = std::move(mesh);
  return result;
}

Mesh::Mesh()
{
}

Mesh::operator bool() const
{
  return !shapes.empty();
}

bool Mesh::load(const std::string& path)
{
  shapes.clear();
  mats.clear();

  tinyobj::OptLoadConfig config;
  config.triangulate = true;
  config.num_threads = -1;

  Pip::MeshAttrib attrib;
  std::vector<Pip::MeshShape> shapes;
  std::string warn, err;
  bool ok = tinyobj::LoadObjOpt(&attrib, &shapes, &mats, &warn, &err, path.c_str(), "res/", config);

  if (!warn.empty())
    std::cerr << "[WARN] " << path << ": " << warn << std::endl;

  if (!ok) {
    std::cerr << "[ERROR] " << path << ": " << err << std::endl;
    return false;
  }

  if (shapes.empty()) {
    return true;
  }

  // TODO: rewrite to use an element array
  int offset = 0;
  const auto& vs = attrib.vertices;
  const auto& ns = attrib.normals;
  const auto& uvs = attrib.texcoords;
  const auto& ws = attrib.texcoord_ws;
  int shapeIndex = 0;
  for (const auto& shape : shapes) {
    if (shape.mesh.indices.empty()) {
      continue;
    }
    std::string shapeName = shape.name;
    if (shapeName.empty())
      shapeName = "shape_" + std::to_string(shapeIndex++);
    Shape& meshShape = this->shapes[shapeName];
    std::size_t numFaces = shape.mesh.material_ids.size();
    for (std::size_t i = 0; i < numFaces; i++) {
      int matId = shape.mesh.material_ids[i];
      MeshBuffers& mesh = meshShape.meshes[matId];
      for (std::size_t v = 0; v < 3; v++) {
        const auto& idx = shape.mesh.indices[3 * i + v];
        int base = 3 * idx.vertex_index;
        mesh.vertices.emplace_back(Vector3({{ vs[base], vs[base + 1], vs[base + 2] }}));

        if (idx.normal_index >= 0) {
          base = 3 * idx.normal_index;
          mesh.normals.emplace_back(Vector3({{ ns[base], ns[base + 1], ns[base + 2] }}));
        }

        if (idx.texcoord_index >= 0) {
          base = 2 * idx.texcoord_index;
          mesh.uv.emplace_back(Vector3({{ uvs[base], uvs[base + 1], ws[idx.texcoord_index] }}));
        }
      }
    }
  }

  return true;
}

void Mesh::draw(BoundShader* shader)
{
  draw(shader, mats);
}


void Mesh::draw(BoundShader* shader, const Pip::MaterialSet& mats)
{
  for (auto& [_, shape] : shapes) {
    draw(shape, shader, mats);
  }
}

void Mesh::draw(const std::string& shape, BoundShader* shader)
{
  draw(shape, shader, mats);
}

void Mesh::draw(const std::string& shape, BoundShader* shader, const Pip::MaterialSet& mats)
{
  auto iter = shapes.find(shape);
  if (iter != shapes.end())
    draw(iter->second, shader, mats);
}

void Mesh::draw(Mesh::Shape& shape, BoundShader* shader, const Pip::MaterialSet& mats)
{
  for (auto& [matId, mesh] : shape.meshes) {
    if (matId >= 0 && matId < mats.size()) {
      auto [r, g, b] = mats[matId].diffuse;
      auto [sr, sg, sb] = mats[matId].specular;
      glUniform3f(shader->uniform("color"), r, g, b);
      glUniform3f(shader->uniform("specular"), sr, sg, sb);
      glUniform1f(shader->uniform("shiny"), mats[matId].shininess);
    }
    shader->bindVBO("pos", &mesh.vertices);
    shader->bindVBO("norm", &mesh.normals, true);
    shader->bindVBO("uv", &mesh.uv, true);
    glDrawArrays(GL_TRIANGLES, 0, mesh.vertices.count());
  }
}

Pip::AABB Mesh::aabb() const
{
  if (shapes.empty())
    return Pip::AABB();

  if (!cachedAabb) {
    for (const auto& [_, shape] : shapes) {
      cachedAabb.unite(aabb(shape));
    }
  }
  return cachedAabb;
}

Pip::AABB Mesh::aabb(const std::string& shape) const
{
  if (shapes.empty())
    return Pip::AABB();

  auto iter = shapes.find(shape);
  if (iter == shapes.end())
    return Pip::AABB();

  return aabb(iter->second);
}

Pip::AABB Mesh::aabb(const Shape& shape) const
{
  if (shape.cachedAabb.width == 0) {
    using FLOAT = std::numeric_limits<float>;
    float x0 = FLOAT::max(), y0 = FLOAT::max(), z0 = FLOAT::max();
    float x1 = FLOAT::lowest(), y1 = FLOAT::lowest(), z1 = FLOAT::lowest();

    for (const auto& [_, mesh] : shape.meshes) {
      for (const auto& v : mesh.vertices) {
        auto [x, y, z] = v;
        if (x < x0)
          x0 = x;
        if (x > x1)
          x1 = x;
        if (y < y0)
          y0 = y;
        if (y > y1)
          y1 = y;
        if (z < z0)
          z0 = z;
        if (z > z1)
          z1 = z;
      }
    }

    shape.cachedAabb = Pip::AABB(x0, y0, z0, x1 - x0, y1 - y0, z1 - z0);
  }
  return shape.cachedAabb;
}

Pip::AABB Mesh::tightAABB(const Matrix4& transform) const
{
  if (shapes.empty())
    return Pip::AABB();

  Pip::AABB result;
  for (const auto& [_, shape] : shapes) {
    cachedAabb.unite(tightAABB(shape, transform));
  }
  return cachedAabb;
}

Pip::AABB Mesh::tightAABB(const std::string& shape, const Matrix4& transform) const
{
  if (shapes.empty())
    return Pip::AABB();

  auto iter = shapes.find(shape);
  if (iter == shapes.end())
    return Pip::AABB();

  return tightAABB(iter->second, transform);
}


Pip::AABB Mesh::tightAABB(const Mesh::Shape& shape, const Matrix4& transform) const
{
  using FLOAT = std::numeric_limits<float>;
  float x0 = FLOAT::max(), y0 = FLOAT::max(), z0 = FLOAT::max();
  float x1 = FLOAT::lowest(), y1 = FLOAT::lowest(), z1 = FLOAT::lowest();

  for (const auto& [_, mesh] : shape.meshes) {
    for (const auto& v : mesh.vertices) {
      auto [x, y, z, _] = transform * Vector4(v, 1.f);
      if (x < x0)
        x0 = x;
      if (x > x1)
        x1 = x;
      if (y < y0)
        y0 = y;
      if (y > y1)
        y1 = y;
      if (z < z0)
        z0 = z;
      if (z > z1)
        z1 = z;
    }
  }

  return Pip::AABB(x0, y0, z0, x1 - x0, y1 - y0, z1 - z0);
}
