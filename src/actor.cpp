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
