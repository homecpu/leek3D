#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include "collider_sphere.h"

/*
  Contains data for calculating the
  view and projection matrices.
*/

class ColliderSphere;

class Camera
{
  private:
  ColliderSphere collider{};
    
  glm::vec3 position{};
  glm::vec3 up{};
  glm::vec3 right{};
  glm::vec3 forward{};
  static constexpr glm::vec3 globalUp = glm::vec3(0.0f, 1.0f, 0.0f);
  float speed = 2.0f;

  float pitch{};
  float yaw{};

  float fov{};
  float aspect{};
  float nearClip{};
  float farClip{};

  public:
  Camera();
  Camera(glm::vec3 pos);
  Camera(float x, float y, float z);
  void SetSpeed(float inSpeed);
  void Move(glm::vec3 direction);
  void Rotate(float x, float y);
  glm::mat4 GetView();
  glm::mat4 GetProjection();
  float GetFOV();
  void SetFOV(float inFOV);
  float GetAspect();
  void SetAspect(float inAspect);
  glm::vec3 Position();

  ColliderSphere* GetCollider();
  void SetCollider(ColliderSphere cs);
  void UpdatePhysics();
};

#endif
