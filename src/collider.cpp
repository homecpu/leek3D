#include "collider.h"

Collider::Collider()
: center(glm::vec3(0.0f))
{}

Collider::Collider(glm::vec3 inCenter)
: center(inCenter)
{}

glm::vec3 Collider::Center()
{
  return center;
}
