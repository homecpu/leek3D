#ifndef MESH_H
#define MESH_H

#include <glm/glm.hpp>
#include <vector>
#include <string>

#include "material.h"

struct Vertex
{
  glm::vec3 position{};
  glm::vec3 normal{};
  glm::vec2 texcoord{};
};

// struct Texture
// {
//   unsigned int id{};
//   std::string type{};
//   std::string path{};
// };

// class Material;

class Mesh
{
  private:
  unsigned int vao{};
  unsigned int vbo{};
  unsigned int ebo{};
  std::vector<Vertex> vertices{};
  std::vector<Texture> textures{};
  std::vector<unsigned int> indices{};
  
  // void LoadDefault();

  public:
  Mesh();
  Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices);
  Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures);
  
  void Initialize();
  void AddShadowMap(unsigned int id);
  void DrawMesh(Material &material);
};

#endif
