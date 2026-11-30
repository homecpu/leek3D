#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "scene.h"
#include "point_light.h"
#include "directional_light.h"

Scene::Scene()
{
  // Initialize();
}

void Scene::Initialize()
{

}

Camera* Scene::CamPtr()
{
  return &camera;
}

void Scene::AddActor(Actor actor)
{
  actor.AddDirLight(dLight);
  actors.push_back(actor);
}

void Scene::AddLight(Light light)
{
  lights.push_back(light);
}

void Scene::AddDirLight(DirectionalLight dirLight)
{
  dLight = dirLight;
  for(Actor actor : actors)
    actor.AddDirLight(dLight);
}

void Scene::DrawScene()
{
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  
  glm::mat4 model = glm::mat4(1.0f);
  glm::mat4 view = glm::mat4(1.0f);
  glm::mat4 projection = glm::mat4(1.0f);
  glm::mat3 norm = glm::mat3(1.0f);

  view = camera.GetView();
  projection = glm::perspective(glm::radians(60.0f), 1600.0f / 900.0f, 0.1f, 100.0f);
  skybox.SetTransform(view, projection);
  skybox.Draw();

  for(Actor actor : actors){
    actor.SetCamPos(camera.Position());
    model = glm::translate(glm::mat4(1.0f), actor.position);
    norm = glm::transpose(glm::inverse(model));
    actor.SetTransform(model, view, projection);
    actor.SetNorm(norm);
    actor.Draw();
  }
}
