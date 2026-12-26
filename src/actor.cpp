#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "actor.h"
#include "model.h"
#include "collider.h"
#include "collider_plane.h"
#include "collider_sphere.h"


glm::vec3 Transform::Up()
{
  up = glm::cross(forward, right);
  return up;
}

glm::vec3 Transform::Right()
{
  right = glm::normalize(glm::cross(globalUp, forward));
  return right;
}

glm::vec3 Transform::Forward()
{
  glm::vec3 direction{};
  direction.x = glm::cos(glm::radians(rotation.x)) * glm::cos(glm::radians(rotation.y));
  direction.y = glm::sin(glm::radians(rotation.x));
  direction.z = glm::cos(glm::radians(rotation.x)) * glm::sin(glm::radians(rotation.y));
  forward = glm::normalize(direction);
  return forward;
}

glm::mat4 Transform::LocalModel()
{    
  const glm::mat4 tX = glm::rotate(glm::mat4(1.0f), glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
  const glm::mat4 tY = glm::rotate(glm::mat4(1.0f), glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
  const glm::mat4 tZ = glm::rotate(glm::mat4(1.0f), glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));

  const glm::mat4 R = tY * tX * tZ;
  const glm::mat4 T = glm::translate(glm::mat4(1.0f), position);
  const glm::mat4 S = glm::scale(glm::mat4(1.0f), scale);

  return T * R * S;
}

Actor::Actor()
{

}

Actor::~Actor()
{

}

void Actor::Draw(Material mat)
{
  if(model)
    model->Draw(mat);
}

void Actor::AddModel(const char* path)
{
  // model = new Model(path);
  model = std::make_shared<Model>(Model(path));
}

void Actor::AddCollider(ColliderType type)
{
  switch(type)
  {
    case ColliderType::PLANE:
      collider = std::make_shared<ColliderPlane>(ColliderPlane());
    break;

    case ColliderType::SPHERE:
      collider = std::make_shared<ColliderSphere>(ColliderSphere());
    break;

    case ColliderType::BOX:
      std::cout << "Added box collider" << '\n';
    break;

    default:
      std::cout << "Collider type not recognized." << '\n';
    break;
  }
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

void Actor::UpdateSceneGraph()
{
  if(parent)
    transform.model = parent->transform.model * transform.LocalModel();
  else 
    transform.model = transform.LocalModel();

  for(Actor* child : children)
    child->UpdateSceneGraph();
}

void Actor::SetPosition(glm::vec3 pos)
{
  transform.position = pos;
  transform.model = transform.LocalModel();
}

void Actor::Rotate(glm::vec3 rot)
{
  transform.rotation = rot;
  transform.model = transform.LocalModel();
}

void Actor::Scale(glm::vec3 scale)
{
  transform.scale = scale;
  transform.model = transform.LocalModel();
}

glm::vec3 Actor::GetPosition()
{
  return transform.position;
}

glm::vec3 Actor::GetRotation()
{
  return transform.rotation;
}

glm::vec3 Actor::GetScale()
{
  return transform.scale;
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
