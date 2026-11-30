#ifndef ACTOR_H
#define ACTOR_H

#include <glm/glm.hpp>
#include "model.h"
#include "material.h"

/*
  TODO:
  Refactor material into model class.
  Rework system for sending lighting data to materials.
*/

class DirectionalLight;
class PointLight;

class Actor
{
  private:
  Model model;
  Material material;
  
  public:
  const char* name{};
  glm::vec3 position{};

  Actor();
  void AddModel(const char* path);
  void AddMaterial(const char* path);
  void UseMaterial(Material mat);
  void SetPosition(glm::vec3 pos);
  void SetTransform(glm::mat4 M, glm::mat4 V, glm::mat4 P);
  void SetNorm(glm::mat3 N);
  void AddDirLight(DirectionalLight dLight);
  void AddPointLight(PointLight pLight);
  void SetCamPos(glm::vec3 camPos);
  void Draw();
};

#endif
