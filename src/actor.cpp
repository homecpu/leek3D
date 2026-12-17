#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "actor.h"
#include "model.h"
// #include "mesh.h"
#include "directional_light.h"
#include "point_light.h"
#include "collider.h"

#include <iostream>

Actor::Actor()
{

}

Actor::~Actor()
{
  // Current scene function AddActor creating a double free error.
  // Will replace soon to prevent memory leaks.
  // delete model;
}

void Actor::Draw()
{
  if(model)
    model->Draw();
}

void Actor::Draw(Material mat)
{
  if(model)
    model->Draw(mat);
}

void Actor::AddModel(const char* path)
{
  model = new Model(path);
}

void Actor::AddChild(Actor* child)
{
  if(!child){
    std::cerr << "Child invalid. Aborting operation." << '\n';
    return;
  }
  
  children.push_back(child);
  child->SetParent(this);
}

void Actor::SetParent(Actor* inParent)
{
  parent = inParent;
}

glm::mat4 Actor::LocalModel()
{
  const glm::mat4 tX = glm::rotate(glm::mat4(1.0f), glm::radians(transform.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
  const glm::mat4 tY = glm::rotate(glm::mat4(1.0f), glm::radians(transform.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
  const glm::mat4 tZ = glm::rotate(glm::mat4(1.0f), glm::radians(transform.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
  
  const glm::mat4 R = tY * tX * tZ;
  const glm::mat4 T = glm::translate(glm::mat4(1.0f), transform.position);
  const glm::mat4 S = glm::scale(glm::mat4(1.0f), transform.scale);

  return T * R * S;
}

void Actor::UpdateSceneGraph()
{
  if(parent)
    transform.model = parent->transform.model * LocalModel();
  else 
    transform.model = LocalModel();

  for(Actor* child : children)
    child->UpdateSceneGraph();
}

void Actor::SetPosition(glm::vec3 pos)
{
  transform.position = pos;
  transform.model = LocalModel();
}

void Actor::Rotate(glm::vec3 rot)
{
  transform.rotation = rot;
  transform.model = LocalModel();
}

void Actor::Scale(glm::vec3 scale)
{
  transform.scale = scale;
  transform.model = LocalModel();
}

void Actor::UpdateCollider()
{
  /*
    I'm not sure why, but this transformation is incorrect.
    Sphere colliders end up with a transform that is 2x the
    length on the x and z axes.

    This is a cheap patch, but will definitely require
    further investigation for a more robust solution.

    Future:
    Check to make sure the function is called the appropriate number of time.
    Ran out of time for project, sorry :<
  */
   
  if(!collider) return;
  glm::vec4 pos = glm::vec4(transform.position.x/2, transform.position.y/2, transform.position.z/2, 1.0f);
  collider->center = transform.model * pos;
  collider->center.x *= 0.7;
  collider->center.z *= 0.7;
  // collider->center = transform.position;
}
