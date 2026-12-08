#include "physics_engine.h"
#include "collider_plane.h"
#include "collider_sphere.h"

#include <iostream>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

PhysicsEngine::PhysicsEngine()
{}

void PhysicsEngine::TestSpherePlane(ColliderSphere& sphere, ColliderPlane& plane)
{
  glm::vec3 hitPoint = sphere.center - (sphere.Radius() * plane.Normal());
  // float distance = glm::dot(hitPoint, glm::normalize(plane.Normal()) - plane.center.y);
  float distance = hitPoint.y - plane.center.y;
  
  if(distance <= 0){
    glm::vec3 delta = (-distance) * plane.Normal();
    sphere.center += delta;
  }

  std::cout << glm::to_string(sphere.center) << '\n';
}

void PhysicsEngine::TestSphereSphere(ColliderSphere& sphere1, ColliderSphere& sphere2)
{
  // In this situation, sphere2 is static while sphere 1 is not.
  float distance = glm::distance(sphere1.center, sphere2.center);
  bool contact = (distance <= (sphere1.Radius() + sphere2.Radius()));

  if(contact){
    glm::vec3 dir = sphere1.center - sphere2.center;
    float dist = glm::length(dir);
    float overlap = (sphere1.Radius() + sphere2.Radius()) - distance;
    sphere1.center += overlap * (dir/dist);
  }
}
