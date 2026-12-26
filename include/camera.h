#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include "actor.h"

/*
  Contains data for calculating the
  view and projection matrices.
*/

class ColliderSphere;

class Camera : public Actor
{
  private:
  float speed = 2.0f;

  float fov{};
  float aspect{};
  float nearClip{};
  float farClip{};

  public:
  Camera();
  Camera(glm::vec3 pos);
  Camera(float x, float y, float z);
  glm::vec3 Position();
  void SetSpeed(float inSpeed);
  void Move(glm::vec3 direction);
  void Rotate(float x, float y);
  glm::mat4 GetView();
  glm::mat4 GetProjection();
  float GetFOV();
  void SetFOV(float inFOV);
  float GetAspect();
  void SetAspect(float inAspect);

  ColliderSphere* GetCollider();
  // std::shared_ptr<ColliderSphere> GetCollider();
  void SetCollider(ColliderSphere* cs);
  void UpdatePhysics();
};

#endif
