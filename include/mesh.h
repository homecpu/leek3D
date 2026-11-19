#ifndef MESH_H
#define MESH_H

#include <string>
#include "cgltf.h"
#include "material.h"

class Mesh
{
  private:
  unsigned int vao{};
  Material material;
  // Add info on vertex data for drawing (size)

  void LoadDefault();
  void LoadGLTF(cgltf_data* data);

  public:
  Mesh();
  Mesh(const char* path);
  Mesh(std::string path);
  
  void Initialize(std::string path);
  void DrawMesh();
};

#endif
