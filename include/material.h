#ifndef MATERIAL_H
#define MATERIAL_H

#include <vector>
#include <string>
#include <glm/glm.hpp>

enum TexFilter
{
  Nearest,
  Linear
};

struct Texture
{
  unsigned int id{};
  std::string type{};
  std::string path{};
};

class Light;

class Material
{
  private:
  TexFilter filter{};
  unsigned int shader{};
  std::string path{};
  std::vector<Texture> textures{};

  void Compile(const char* vertex, const char* fragment);
  
  public:
  Material();
  Material(const char* inPath);
  Material(std::string inPath);
  void AddTexture(unsigned int id, std::string type);
  void LoadShader(std::string path);
  void UseMaterial();
  void SetFilter(TexFilter inFilter);
  void BindMeshTextures(std::vector<Texture> inTex);
  std::string Path();
  unsigned int ShaderID();

  // Rework this!
  void SetInt(const char* name, int value);
  void SetFloat(const char* name, float value);
  void SetVec3(const char* name, float x, float y, float z);
  void SetVec3(const char* name, glm::vec3 value);
  void SetMat3(const char* name, glm::mat3 value);
  void SetMat4(const char* name, glm::mat4 value);
  void SetTransform(glm::mat4 M, glm::mat4 V, glm::mat4 P, glm::mat3 N);
  void AddLight(std::string name, Light* light);
};

#endif
