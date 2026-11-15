#ifndef MESH_H
#define MESH_H

class Material;

class Mesh
{
  private:
  unsigned int vao{};
  Material material{};

  public:
  Mesh();
  Mesh(const char* path);
  Initialize();
}

#endif
