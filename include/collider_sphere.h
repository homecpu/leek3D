#ifndef COLLIDER_SPHERE_H
#define COLLIDER_SPHERE_H

#include "collider.h"

class ColliderSphere : public Collider
{
  private:
  float radius{};

  public:
  ColliderSphere();
  ColliderSphere(glm::vec3 inCenter);
  ColliderSphere(glm::vec3 inCenter, float inRad);
  float Radius();
};

#endif
