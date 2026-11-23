#include "actor.h"
#include "mesh.h"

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

void Actor::SetTransform(glm::mat4 M, glm::mat4 V, glm::mat4 P)
{
  material.UseMaterial();
  material.SetMat4("model", M);
  material.SetMat4("view", V);
  material.SetMat4("projection", P);
}
