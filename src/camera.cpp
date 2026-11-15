#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.h"

Camera::Camera()
{}

Camera::Camera(glm::vec3 pos)
: position(pos)
{}

Camera::Camera(float x, float y, float z)
: position(glm::vec3(x, y, z))
{}

void Camera::SetSpeed(float inSpeed)
{
  speed = inSpeed;
}

void Camera::Move(glm::vec3 direction)
{
  right = normalize(cross(globalUp, forward));
  glm::vec3 dir = direction.z*forward + direction.x*right + direction.y*up;
  position += dir * speed;
  std::cout << position.x << position.y << position.z  << std::endl;
}

glm::mat4 Camera::GetView()
{
  forward = glm::vec3(0.0f, 0.0f, -1.0f);
  glm::mat4 view = glm::lookAt(position, position + forward, globalUp);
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
