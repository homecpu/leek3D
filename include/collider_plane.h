#ifndef COLLIDER_PLANE_H 
#define COLLIDER_PLANE_H

#include "collider.h"

class ColliderPlane : public Collider
{
  private:
  glm::vec3 normal{};
  glm::vec3 minPoint{};
  glm::vec3 maxPoint{};

  public:
  ColliderPlane();
  ColliderPlane(glm::vec3 inCenter);
  ColliderPlane(glm::vec3 inCenter, glm::vec3 min, glm::vec3 max);

  void Initialize();
  
  glm::vec3 Normal();
};

#endif
