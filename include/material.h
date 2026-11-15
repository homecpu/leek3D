#ifndef MATERIAL_H
#define MATERIAL_H

#include <string>

class Material
{
  private:
  unsigned int shader{};
  void Compile(const char* vertex, const char* fragment);
  
  public:
  Material(const char* path);
  Material(std::string path);
  void LoadShader(const char* path);
  void UseMaterial();
};

#endif
