#ifndef ACTOR_H
#define ACTOR_H

#include <glm/glm.hpp>
#include "mesh.h"

class Actor
{
  private:
  Mesh mesh{};

  public:
  const char* name{};
  glm::vec3 position{};

  Actor();
  void AddMesh(const char* path);
  void Draw();
};

#endif
