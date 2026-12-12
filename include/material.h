#ifndef MATERIAL_H
#define MATERIAL_H

#include <vector>
#include <string>
#include <glm/glm.hpp>
// #include <assimp/scene.h>

// enum TexFilter
// {
//   Nearest,
//   Linear
// };

// struct Texture
// {
//   unsigned int id{};
//   std::string type{};
//   std::string path{};
// };

class Material
{
  private:
  unsigned int shader{};
  // std::vector<Texture> textures{};
  void Compile(const char* vertex, const char* fragment);
  // TexFilter filter{};
  
  public:
  Material();
  Material(const char* path);
  Material(std::string path);
  void LoadShader(const char* path);
  void UseMaterial();
  // void SetFilter(TexFilter inFilter);
  // void LoadTextures(aiMaterial* mat, aiTextureType type, std::string name);
  // unsigned int LoadTexFile(const char* path);

  // Rework this!
  void SetInt(const char* name, int value);
  void SetFloat(const char* name, float value);
  void SetVec3(const char* name, float x, float y, float z);
  void SetVec3(const char* name, glm::vec3 value);
  void SetMat3(const char* name, glm::mat3 value);
  void SetMat4(const char* name, glm::mat4 value);
};

#endif
