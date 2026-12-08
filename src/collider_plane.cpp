#include "collider_plane.h"

ColliderPlane::ColliderPlane()
: Collider(), minPoint(glm::vec3(-1.0f, 0.0f, -1.0f)), maxPoint(glm::vec3(1.0f, 0.0f, 1.0f))
{
  Initialize();
}

ColliderPlane::ColliderPlane(glm::vec3 inCenter)
: Collider(inCenter), minPoint(glm::vec3(-1.0f, 0.0f, -1.0f)), maxPoint(glm::vec3(1.0f, 0.0f, 1.0f))
{
  Initialize();
}

ColliderPlane::ColliderPlane(glm::vec3 inCenter, glm::vec3 min, glm::vec3 max)
: Collider(inCenter), minPoint(min), maxPoint(max)
{
  Initialize();
}

void ColliderPlane::Initialize()
{
  // min and max should probably be represented in world coords.
  // and should check for their validity.

  // glm::vec3 v1 = glm::normalize(minPoint - center);
  // glm::vec3 v2 = glm::normalize(maxPoint - center);
  // normal = glm::vec3(glm::dot(v1, v2));
  normal = glm::vec3(0.0f, 1.0f, 0.0f);
}

glm::vec3 ColliderPlane::Normal()
{
  return normal;
}
