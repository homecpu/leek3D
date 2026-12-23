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
  glm::mat4 model = glm::mat4(1.0f);

  glm::vec3 up{};
  glm::vec3 right{};
  glm::vec3 forward = glm::vec3(0.0f, 0.0f, -1.0f);
  static constexpr glm::vec3 globalUp = glm::vec3(0.0f, 1.0f, 0.0f);

  // glm::vec3 Up()
  // {
  //   up = glm::cross(forward, right);
  //   return up;
  // }
  
  glm::vec3 Up();
  glm::vec3 Right();
  glm::vec3 Forward();
  glm::mat4 LocalModel();
  
  // glm::vec3 Right()
  // {
  //   right = glm::normalize(glm::cross(globalUp, forward));
  //   return right;
  // }
  
  // glm::vec3 Forward()
  // {
  //   glm::vec3 direction{};
  //   direction.x = glm::cos(glm::radians(rotation.x)) * glm::cos(glm::radians(rotation.y));
  //   direction.y = glm::sin(glm::radians(rotation.x));
  //   direction.z = glm::cos(glm::radians(rotation.x)) * glm::sin(glm::radians(rotation.y));
  //   forward = glm::normalize(direction);
  //   return forward;
  // }
  
  // glm::mat4 LocalModel()
  // {    
  //   const glm::mat4 tX = glm::rotate(glm::mat4(1.0f), glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
  //   const glm::mat4 tY = glm::rotate(glm::mat4(1.0f), glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
  //   const glm::mat4 tZ = glm::rotate(glm::mat4(1.0f), glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));

  //   const glm::mat4 R = tY * tX * tZ;
  //   const glm::mat4 T = glm::translate(glm::mat4(1.0f), position);
  //   const glm::mat4 S = glm::scale(glm::mat4(1.0f), scale);

  //   return T * R * S;
  // }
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
