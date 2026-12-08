#include "collider_sphere.h"

ColliderSphere::ColliderSphere()
: Collider(), radius(1.0f)
{}

ColliderSphere::ColliderSphere(glm::vec3 inCenter)
: Collider(inCenter), radius(1.0f)
{}

ColliderSphere::ColliderSphere(glm::vec3 inCenter, float inRad)
: Collider(inCenter), radius(inRad)
{}

float ColliderSphere::Radius()
{
  return radius;
}
