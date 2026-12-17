#include <iostream>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "scene.h"
#include "model.h"

#include "collider_plane.h"
#include "collider_sphere.h"

Scene::Scene()
{
  Initialize();
}

void Scene::Initialize()
{
  shadowMat = Material("../src/shaders/simple_depth.glsl");
  shadowMat.UseMaterial();
  glGenFramebuffers(1, &depthFBO);
  glGenTextures(1, &depthTex);
  glBindTexture(GL_TEXTURE_2D, depthTex);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_W, SHADOW_H, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

  glBindFramebuffer(GL_FRAMEBUFFER, depthFBO);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTex, 0);
  glDrawBuffer(GL_NONE);  // Disable writing to color buffer.
  glReadBuffer(GL_NONE);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);

  dLight.SetPosition(glm::vec3(-12.0f, 15.0f, 0.0f));
  dLight.SetDirection(glm::vec3(1.0f, -0.6f, 0.0f));
  glm::vec3 col = glm::vec3(0.80f, 0.65f, 0.43f);
  dLight.SetColor(col, glm::vec3(1.0f), col);

  parent.SetPosition(glm::vec3(0.0f, 10.0f, 0.0f));

  // float angle = 0.0f;
  // for(int i = 0; i < 6; i++){
  //   Actor child;
  //   ColliderSphere* collider = new ColliderSphere(glm::vec3(0.0f), 0.3f);
  //   child.collider = collider;
  //   child.UpdateCollider();
  //   child.AddModel("../res/models/sphere/uvsphere.obj");
  //   child.model->material = new Material("../src/shaders/lit_tex.glsl");
  //   // child.AddDirLight(dLight);

  //   // Set position.
  //   float x = radius * glm::cos(i * 45.0f);
  //   float z = radius * glm::sin(i * 45.0f);
  //   glm::vec3 pos = glm::vec3(x, 0.0f, z);
  //   // child.SetShadowTex(depthTex);
  //   child.SetPosition(pos);
  //   children.push_back(child);
  //   // angle += 45.0f;
  // }

  // for(int i = 0; i < children.size(); i++)
  //   parent.AddChild(&children[i]);
}

void Scene::ProcessPhysics()
{
  for(int i = 0; i < actors.size(); i++){
    if(!actors[i].collider)
      continue;
    
    actors[i].UpdateCollider();
    if(ColliderSphere* cs = dynamic_cast<ColliderSphere*>(actors[i].collider)){
      physics.TestSphereSphere(*camera.GetCollider(), *cs);
    }
    else if(ColliderPlane* cp = dynamic_cast<ColliderPlane*>(actors[i].collider)){
      physics.TestSpherePlane(*camera.GetCollider(), *cp);
    }
    else{
      std::cerr << "Collider cast failed for " << i << "th actor" << '\n';
    }
  }

  // for(int i = 0; i < children.size(); i++){
  //   if(!children[i].collider)
  //     continue;
  
  //   children[i].UpdateCollider();
  //   if(ColliderSphere* cs = dynamic_cast<ColliderSphere*>(children[i].collider)){
  //     physics.TestSphereSphere(*camera.GetCollider(), *cs);
  //     // std::cout << cs->center.x << ":"  << cs->center.y << ":" << cs->center.z << '\n';
  //   }
  //   else if(ColliderPlane* cp = dynamic_cast<ColliderPlane*>(children[i].collider)){
  //     physics.TestSpherePlane(*camera.GetCollider(), *cp);
  //   }
  //   else{
  //     std::cerr << "Collider cast failed for " << i << "th actor" << '\n';
  //   }
  // }


  camera.UpdatePhysics();

  // Spin parent.
  // glm::vec3 rot = glm::vec3(0.0f, time * 10, 0.0f);
  // parent.Rotate(rot);
}

Camera* Scene::CamPtr()
{
  return &camera;
}

void Scene::AddActor(Actor actor)
{
  // actor.AddDirLight(dLight);
  // actor.SetShadowTex(depthTex);
  if(actor.model){
    if(actor.model->material){
      actor.model->material->AddLight("dLight", &dLight);
      actor.model->material->AddTexture(depthTex, "shadow");
      std::cout << "Initialized actor material. \n";
    }
  }

  std::cout << "pushing actor\n";
  actors.push_back(actor);
  std::cout << "actor pushed \n";
}

void Scene::AddLight(Light light)
{
  lights.push_back(light);
}

void Scene::AddDirLight(DirectionalLight dirLight)
{
  dLight = dirLight;
  for(int i = 0; i < actors.size(); i++){
    if(actors[i].model)
    if(actors[i].model->material)
      actors[i].model->material->AddLight("dLight", &dLight);
  }
  
  // for(Actor actor : actors)
    // actor.AddDirLight(dLight);
}

void Scene::SetViewport(unsigned int width, unsigned int height)
{
  viewportWidth = width;
  viewportHeight = height;
}

void Scene::DrawScene()
{  
  // Render shadows.
  glViewport(0, 0, SHADOW_W, SHADOW_H);
  glBindFramebuffer(GL_FRAMEBUFFER, depthFBO);
  glClear(GL_DEPTH_BUFFER_BIT);
  
  glm::mat4 model = glm::mat4(1.0f);
  glm::mat4 view = glm::mat4(1.0f);
  glm::mat4 projection = glm::mat4(1.0f);
  glm::mat3 norm = glm::mat3(1.0f);

  glm::vec3 pos = dLight.Position();

  view = glm::lookAt(pos, glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
  projection = glm::ortho(-100.0f, 100.0f, -100-.0f, 100.0f, 0.01f, 150.0f);
  glm::mat4 lightSpace = projection * view;
  
  shadowMat.UseMaterial();
  for(Actor actor : actors){
    actor.UpdateSceneGraph();
    if(!actor.model) 
      continue;
    
    model = actor.transform.model;
    norm = glm::transpose(glm::inverse(model));
    shadowMat.SetTransform(model, view, projection, norm);
    // actor.SetTransform(&shadowMat, model, view, projection);
    // actor.SetNorm(&shadowMat, norm);
    actor.Draw(shadowMat);
  }

  // parent.UpdateSceneGraph();

  // for(Actor child : children){
  //   child.UpdateSceneGraph();
  //   model = child.transform.model;
  //   norm = glm::transpose(glm::inverse(model));
  //   shadowMat.SetTransform(model, view, projection, norm);
  //   // child.SetTransform(&shadowMat, model, view, projection);
  //   // child.SetNorm(norm);
  //   child.Draw(shadowMat);
  // }

  glBindFramebuffer(GL_FRAMEBUFFER, 0);

  // Render scene.
  glViewport(0, 0, viewportWidth, viewportHeight);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  model = glm::mat4(1.0f);
  view = glm::mat4(1.0f);
  projection = glm::mat4(1.0f);
  norm = glm::mat3(1.0f);

  view = camera.GetView();
  projection = glm::perspective(glm::radians(60.0f), (float)viewportWidth / (float)viewportHeight, 0.1f, 100.0f);
  skybox.SetTransform(view, projection);
  skybox.Draw();

  for(Actor actor : actors){
    // actor.SetCamPos(camera.Position());
    actor.UpdateSceneGraph();
    if(!actor.model)
      continue;

    
    model = actor.transform.model;
    norm = glm::transpose(glm::inverse(model));
    // actor.SetTransform(model, view, projection);
    // actor.SetNorm(norm);
    // actor.SetShadow(lightSpace);
    actor.model->material->UseMaterial();
    actor.model->material->SetVec3("camPos", camera.Position());
    actor.model->material->SetTransform(model, view, projection, norm);
    actor.model->material->SetMat4("lightSpace", lightSpace);
    actor.Draw();
  }

  // for(Actor child : children){
  //   // child.SetCamPos(camera.Position());
  //   child.UpdateSceneGraph();
  //   model = child.transform.model;
  //   norm = glm::transpose(glm::inverse(model));
  //   // child.SetTransform(model, view, projection);
  //   // child.SetNorm(norm);
  //   // child.SetShadow(lightSpace);
  //   child.model->material->SetVec3("camPos", camera.Position());
  //   child.model->material->SetTransform(model, view, projection, norm);
  //   child.model->material->SetMat4("lightSpace", lightSpace);
  //   child.Draw();
  // }
}
