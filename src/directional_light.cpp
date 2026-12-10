#include "directional_light.h"

DirectionalLight::DirectionalLight()
: Light(), direction(1.0f, -0.60f, -1.0f)
{
  
}

DirectionalLight::DirectionalLight(glm::vec3 pos, glm::vec3 amb, glm::vec3 diff, glm::vec3 spec, glm::vec3 dir)
: Light(pos, amb, diff, spec), direction(dir)
{
  
}

glm::vec3 DirectionalLight::Direction()
{
  return direction;
}

void DirectionalLight::SetDirection(glm::vec3 dir)
{
  direction = dir;
}
