#ifndef ACTOR_H
#define ACTOR_H

#include <vector>
#include <glm/glm.hpp>

/*
  TODO:
  Fix collision detection.
*/

struct Transform
{
  glm::vec3 position = glm::vec3(0.0f);
  glm::vec3 rotation = glm::vec3(0.0f);
  glm::vec3 scale = glm::vec3(1.0f);
  // glm::mat4 model = glm::mat4(1.0f);

  glm::vec3 up{};
  glm::vec3 right{};
  glm::vec3 forward{};

  glm::mat4 Model();
  glm::vec3 Up();
  glm::vec3 Right();
  glm::vec3 Forward();
};

class Collider;
class Material;
class Model;

class Actor
{
  private:
  // Model* model;
  
  public:
  const char* name{};
  Transform transform{};
  Model* model{};
  Collider* collider{};

  Actor();
  ~Actor();
  void AddModel(const char* path);
  void Draw();
  void Draw(Material mat);

  // SCENE GRAPH.
  Actor* parent{};
  std::vector<Actor*> children{};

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
