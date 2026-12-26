#ifndef ACTOR_H
#define ACTOR_H

#include <vector>
#include <glm/glm.hpp>
#include <memory>
#include "collider.h"

/*
  TODO:
  Fix collision detection.
*/

enum ColliderType
{
  PLANE,
  SPHERE,
  BOX
};

struct Transform
{
  glm::vec3 position = glm::vec3(0.0f);
  glm::vec3 rotation = glm::vec3(0.0f);
  glm::vec3 scale = glm::vec3(1.0f);
  glm::mat4 model = glm::mat4(1.0f);

  glm::vec3 up{};
  glm::vec3 right{};
  glm::vec3 forward = glm::vec3(0.0f, 0.0f, -1.0f);
  static constexpr glm::vec3 globalUp = glm::vec3(0.0f, 1.0f, 0.0f);
  
  glm::vec3 Up();
  glm::vec3 Right();
  glm::vec3 Forward();
  glm::mat4 LocalModel();
};

class Collider;
class Material;
class Model;

class Actor
{
  public:
  const char* name{};
  Transform transform{};
  std::shared_ptr<Model> model{};
  std::shared_ptr<Collider> collider{};

  Actor();
  ~Actor();
  void Draw();
  void Draw(Material mat);
  void SetPosition(glm::vec3 pos);
  void Rotate(glm::vec3 rot);
  void Scale(glm::vec3 scale);
  glm::vec3 GetPosition();
  glm::vec3 GetRotation();
  glm::vec3 GetScale();
  void AddModel(const char* path);
  void AddCollider(ColliderType type);

  // SCENE GRAPH.
  Actor* parent{};
  std::vector<Actor*> children{};

  void AddChild(Actor* child);
  void SetParent(Actor* inParent);
  void UpdateSceneGraph();

  void UpdateCollider();
};

#endif
