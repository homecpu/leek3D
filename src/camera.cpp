#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.h"
#include "collider_sphere.h"

Camera::Camera()
: Actor()
{
  transform.position = glm::vec3(0.0f, 0.0f, 3.0f);
  transform.forward = glm::vec3(0.0f, 0.0f, -1.0f);
  transform.right = glm::normalize(glm::cross(transform.globalUp, transform.forward));
  transform.up = glm::cross(transform.forward, transform.right);

  // collider = new ColliderSphere();
  collider = std::make_shared<ColliderSphere>(ColliderSphere());
}

Camera::Camera(glm::vec3 pos)
: Actor()
{  
  transform.position = pos;
  transform.forward = glm::vec3(0.0f, 0.0f, -1.0f);
  transform.right = glm::normalize(glm::cross(transform.globalUp, transform.forward));
  transform.up = glm::cross(transform.forward, transform.right);

  // collider = new ColliderSphere();
  collider = std::make_shared<ColliderSphere>(ColliderSphere());
}

Camera::Camera(float x, float y, float z)
: Actor()
{
  transform.position = glm::vec3(x, y, z);
  transform.forward = glm::vec3(0.0f, 0.0f, -1.0f);
  transform.right = glm::normalize(glm::cross(transform.globalUp, transform.forward));
  transform.up = glm::cross(transform.forward, transform.right);

  // collider = new ColliderSphere();
  collider = std::make_shared<ColliderSphere>(ColliderSphere());
}

void Camera::SetSpeed(float inSpeed)
{
  speed = inSpeed;
}

void Camera::Move(glm::vec3 direction)
{
  glm::vec3 dir = (direction.z * transform.Forward()) + (direction.x * transform.Right()) + (direction.y * transform.globalUp);
  transform.position += dir * speed;
  if(collider)
    collider->center = transform.position;
}

void Camera::Rotate(float x, float y)
{
  transform.rotation.y += x;
  transform.rotation.x -= y;
  if(transform.rotation.x > 89.0f) transform.rotation.x = 89.0f;
  if(transform.rotation.x < -89.0f) transform.rotation.x = -89.0f;
  transform.Forward();
  transform.Right();
  transform.Up();
}

glm::mat4 Camera::GetView()
{
  glm::mat4 view = glm::lookAt(transform.position, transform.position + transform.forward, transform.globalUp);
  return view;
}

glm::mat4 Camera::GetProjection()
{
  glm::mat4 projection = glm::perspective(fov, aspect, 0.1f, 100.0f);
  return projection;
}

float Camera::GetFOV()
{
  return fov;
}

void Camera::SetFOV(float inFOV)
{
  fov = inFOV;
}

float Camera::GetAspect()
{
  return aspect;
}

void Camera::SetAspect(float inAspect)
{
  aspect = inAspect;
}

glm::vec3 Camera::Position()
{
  return transform.position;
}

ColliderSphere* Camera::GetCollider()
{
  // ColliderSphere* cs = static_cast<ColliderSphere*>(collider);
  // std::shared_ptr<ColliderSphere> cs = std::static_pointer_cast<ColliderSphere>(collider);
  ColliderSphere* cs = static_cast<ColliderSphere*>(collider.get());
  return cs;
}

void Camera::SetCollider(ColliderSphere* cs)
{
  if(!cs){
    std::cerr << "Incoming collider to camera invalid." << '\n';
    return;
  }
  
  collider = std::shared_ptr<ColliderSphere>(cs);
}

void Camera::UpdatePhysics()
{
  if(!collider) return;
  transform.position = collider->center;
}
