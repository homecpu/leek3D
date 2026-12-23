#ifndef LIGHT_H
#define LIGHT_H

#include <glm/glm.hpp>
#include "actor.h"

class Light : public Actor
{
  protected:
  // Position now coming from actor transform.
  // glm::vec3 position{};
  glm::vec3 ambient{};
  glm::vec3 diffuse{};
  glm::vec3 specular{};

  public:
  Light();
  virtual ~Light() = default;
  Light(glm::vec3 pos, glm::vec3 amb, glm::vec3 diff, glm::vec3 spec);
  glm::vec3 Position();
  glm::vec3 Ambient();
  glm::vec3 Diffuse();
  glm::vec3 Specular();

  // void SetPosition(glm::vec3 pos);
  void SetColor(glm::vec3 amb, glm::vec3 diff, glm::vec3 spec);
};

#endif
