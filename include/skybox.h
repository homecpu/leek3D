#ifndef SKYBOX_H
#define SKYBOX_H

#include <vector>
#include <string>
#include <glm/glm.hpp>
#include "material.h"

/*
  ASSETS:
  Sky Textures by bumbadida on Itch.io

  TODO:
  Optimize with early depth testing.
*/

class Skybox
{
  private:
  Material material;
  std::vector<std::string> faces{};
  unsigned int vao{};
  unsigned int vbo{};
  unsigned int texture{};
  
  void Initialize(std::string path);

  public:
  Skybox();
  Skybox(const char* path);
  Skybox(std::string path);
  Material* GetMaterial();
  void SetTransform(glm::mat4 V, glm::mat4 P);
  void Draw();
};

#endif
