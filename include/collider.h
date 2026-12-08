#ifndef COLLIDER_H
#define COLLIDER_H

#include <glm/glm.hpp>

class Collider
{
  protected:
  // glm::vec3 center{};

  public:
  glm::vec3 center{};

  Collider();
  Collider(glm::vec3 inCenter);
  glm::vec3 Center();
  virtual ~Collider() = default;
};

#endif
