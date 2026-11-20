#ifndef MESH_H
#define MESH_H

#include <vector>
#include <string>
#include "material.h"

class Mesh
{
  private:
  unsigned int vao{};
  unsigned int vbo{};
  std::vector<float> vertices{};
  std::vector<int> indices{};
  
  Material material;

  void LoadDefault();

  public:
  Mesh();
  Mesh(const char* path);
  Mesh(std::string path);
  
  void Initialize(std::string path);
  void DrawMesh();
};

#endif
