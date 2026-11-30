#include "actor.h"
#include "mesh.h"
#include "directional_light.h"
#include "point_light.h"

Actor::Actor()
{

}

void Actor::Draw()
{
  model.Draw(material);
}

void Actor::AddModel(const char* path)
{
  model = Model(path);
}

void Actor::AddMaterial(const char* path)
{
  material = Material(path);
}

void Actor::UseMaterial(Material mat)
{
  material = mat;
}

void Actor::AddDirLight(DirectionalLight dLight)
{
  material.UseMaterial();
  material.SetVec3("dLight.ambient", dLight.Ambient());
  material.SetVec3("dLight.diffuse", dLight.Diffuse());
  material.SetVec3("dLight.specular", dLight.Specular());
  material.SetVec3("dLight.direction", dLight.Direction());
}

void Actor::AddPointLight(PointLight pLight)
{
  material.UseMaterial();
  material.SetVec3("pLight.position", pLight.Position());
  material.SetVec3("pLight.ambient", pLight.Ambient());
  material.SetVec3("pLight.diffuse", pLight.Diffuse());
  material.SetVec3("pLight.specular", pLight.Specular());
  material.SetFloat("pLight.", pLight.Constant());
  material.SetFloat("pLight.", pLight.Linear());
  material.SetFloat("pLight.", pLight.Quadratic());
}

void Actor::SetPosition(glm::vec3 pos)
{
  position = pos;
}

void Actor::SetTransform(glm::mat4 M, glm::mat4 V, glm::mat4 P)
{
  material.UseMaterial();
  material.SetMat4("model", M);
  material.SetMat4("view", V);
  material.SetMat4("projection", P);
}

void Actor::SetNorm(glm::mat3 N)
{
  material.UseMaterial();
  material.SetMat3("norm", N);
}

void Actor::SetCamPos(glm::vec3 camPos)
{
  material.SetVec3("camPos", camPos);
}
