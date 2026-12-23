#ifndef DIRECTIONAL_LIGHT_H
#define DIRECTIONAL_LIGHT_H

#include "light.h"

class DirectionalLight : public Light
{
  private:
  // Direction will be aligned along the light's z axis.
  // glm::vec3 direction{};

  public:
  DirectionalLight();
  DirectionalLight(glm::vec3 pos, glm::vec3 amb, glm::vec3 diff, glm::vec3 spec, glm::vec3 dir);
  glm::vec3 Direction();
  // void SetDirection(glm::vec3 dir);
};

#endif
