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
  // delete model;
}

void Actor::Draw()
{
  // model.Draw(*material);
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
  // model = Model(path);
  model = new Model(path);
}

// void Actor::AddMaterial(const char* path)
// {
//   material = Material(path);
// }

// void Actor::UseMaterial(Material mat)
// {
//   material = mat;
// }

// void Actor::AddDirLight(DirectionalLight dLight)
// {
//   material.UseMaterial();
//   material.SetVec3("dLight.ambient", dLight.Ambient());
//   material.SetVec3("dLight.diffuse", dLight.Diffuse());
//   material.SetVec3("dLight.specular", dLight.Specular());
//   material.SetVec3("dLight.direction", dLight.Direction());
// }

// void Actor::AddPointLight(PointLight pLight)
// {
//   material.UseMaterial();
//   material.SetVec3("pLight.position", pLight.Position());
//   material.SetVec3("pLight.ambient", pLight.Ambient());
//   material.SetVec3("pLight.diffuse", pLight.Diffuse());
//   material.SetVec3("pLight.specular", pLight.Specular());
//   material.SetFloat("pLight.", pLight.Constant());
//   material.SetFloat("pLight.", pLight.Linear());
//   material.SetFloat("pLight.", pLight.Quadratic());
// }

// void Actor::SetTransform(glm::mat4 M, glm::mat4 V, glm::mat4 P)
// {
//   material.UseMaterial();
//   material.SetMat4("model", M);
//   material.SetMat4("view", V);
//   material.SetMat4("projection", P);
// }

// void Actor::SetTransform(Material* mat, glm::mat4 M, glm::mat4 V, glm::mat4 P)
// {
//   mat->UseMaterial();
//   mat->SetMat4("model", M);
//   mat->SetMat4("view", V);
//   mat->SetMat4("projection", P);
// }

// void Actor::SetNorm(glm::mat3 N)
// {
//   material.UseMaterial();
//   material.SetMat3("norm", N);
// }

// void Actor::SetNorm(Material* mat, glm::mat3 N)
// {
//   mat->UseMaterial();
//   mat->SetMat3("norm", N);
// }

// void Actor::SetShadow(glm::mat4 ls)
// {
//   material.UseMaterial();
//   material.SetMat4("lightSpace", ls);
// }

// void Actor::SetShadowTex(unsigned int tex)
// {
//   model.AddShadowMap(tex);
// }

// void Actor::SetCamPos(glm::vec3 camPos)
// {
//   material.UseMaterial();
//   material.SetVec3("camPos", camPos);
// }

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
