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
  void AddMesh(const char* path);
  void AddMaterial(const char* path);
  void Draw();
};

#endif
