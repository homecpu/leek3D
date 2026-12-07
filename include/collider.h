#ifndef COLLIDER_H
#define COLLIDER_H

#include <glm/glm.hpp>

class Collider
{
  protected:
  glm::vec3 center{};

  public:
  Collider();
  Collider(glm::vec3 inCenter);
  glm::vec3 Center();
};

#endif
