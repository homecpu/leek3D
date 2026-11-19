#include "actor.h"
#include "mesh.h"

Actor::Actor()
{
  
}

void Actor::Draw()
{
  mesh.DrawMesh();
}

void Actor::AddMesh(const char* path)
{
  mesh = Mesh(path);
}
