#ifndef ACTOR_H
#define ACTOR_H

#include <vector>
#include <glm/glm.hpp>
// #include "model.h"

/*
  TODO:
  Refactor material into model class.
  Rework system for sending lighting data to materials.
*/

struct Transform
{
  glm::vec3 position = glm::vec3(0.0f);
  glm::vec3 rotation = glm::vec3(0.0f);
  glm::vec3 scale = glm::vec3(1.0f);

  glm::mat4 model = glm::mat4(1.0f);
};

class DirectionalLight;
class PointLight;
class Collider;

class Material;
class Model;

class Actor
{
  private:
  // Model* model;
  
  public:
  const char* name{};
  // glm::vec3 position{};
  Transform transform{};
  Model* model{};
  Collider* collider{};
  Actor* parent{};
  std::vector<Actor*> children{};

  Actor();
  ~Actor();
  void AddModel(const char* path);
  void Draw();
  void Draw(Material mat);

  // SCENE GRAPH.
  void AddChild(Actor* child);
  void SetParent(Actor* inParent);
  glm::mat4 LocalModel();
  void UpdateSceneGraph();
  
  void SetPosition(glm::vec3 pos);
  void Rotate(glm::vec3 rot);
  void Scale(glm::vec3 scale);

  void UpdateCollider();
};

#endif
