#ifndef ACTOR_H
#define ACTOR_H

#include <glm/glm.hpp>
#include "model.h"
#include "material.h"

class Actor
{
  private:
  Model model;
  Material material;
  
  public:
  const char* name{};
  glm::vec3 position{};

  Actor();
  void AddModel(const char* path);
  void AddMaterial(const char* path);
  void SetTransform(glm::mat4 M, glm::mat4 V, glm::mat4 P);
  void Draw();
};

#endif
