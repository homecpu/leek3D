#include "light.h"

Light::Light()
: ambient(glm::vec3(0.1f)), diffuse(glm::vec3(1.0f)), specular(glm::vec3(1.0f))
{
  transform.position = glm::vec3(0.0f);
}

Light::Light(glm::vec3 pos, glm::vec3 amb, glm::vec3 diff, glm::vec3 spec)
: ambient(amb), diffuse(diff), specular(spec)
{
  transform.position = pos;
}

glm::vec3 Light::Position()
{
  // return position;
  return transform.position;
}

glm::vec3 Light::Ambient()
{
  return ambient;
}

glm::vec3 Light::Diffuse()
{
  return diffuse;
}

glm::vec3 Light::Specular()
{
  return specular;
}

// void Light::SetPosition(glm::vec3 pos)
// {
//   transform.position = pos;
// }

 void Light::SetColor(glm::vec3 amb, glm::vec3 diff, glm::vec3 spec)
 {
   ambient = amb;
   diffuse = diff;
   specular = spec;
 }
