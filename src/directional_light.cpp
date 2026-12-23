#include "directional_light.h"

DirectionalLight::DirectionalLight()
: Light()
{
  
}

DirectionalLight::DirectionalLight(glm::vec3 pos, glm::vec3 amb, glm::vec3 diff, glm::vec3 spec, glm::vec3 dir)
: Light(pos, amb, diff, spec)
{
  
}

glm::vec3 DirectionalLight::Direction()
{
  return transform.Forward();
}
