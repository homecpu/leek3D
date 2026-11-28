#ifndef POINT_LIGHT_H
#define POINT_LIGHT_H

#include "light.h"

class PointLight : public Light
{
  private:
  float constant{};
  float linear{};
  float quadratic{};

  public:
  PointLight();
  PointLight(glm::vec3 pos, glm::vec3 amb, glm::vec3 diff, glm::vec3 spec, float cons, float lin, float quad);
  glm::vec3 Position();

  // attenuation coefficients.
  float Constant();
  float Linear();
  float Quadratic();
};

#endif
