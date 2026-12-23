#include "point_light.h"

PointLight::PointLight()
: Light(), constant(1.0f), linear(0.09f), quadratic(0.032f)
{
  
}


PointLight::PointLight(glm::vec3 pos, glm::vec3 amb, glm::vec3 diff, glm::vec3 spec, float cons, float lin, float quad)
: Light(pos, amb, diff, spec), constant(cons), linear(lin), quadratic(quad)
{
  
}

glm::vec3 PointLight::Position()
{
  return transform.position;
}

float PointLight::Constant()
{
  return constant;
}

float PointLight::Linear()
{
  return linear;
}

float PointLight::Quadratic()
{
  return quadratic;
}
