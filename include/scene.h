#ifndef SCENE_H
#define SCENE_H

#include <string>
#include <vector>
#include <unordered_map>
#include "camera.h"
#include "material.h"
#include "skybox.h"
#include "physics_engine.h"
#include "light.h"
#include "point_light.h"
#include "directional_light.h"
#include "actor.h"

class Scene
{
  protected:
  const unsigned int SHADOW_W = 4096;
  const unsigned int SHADOW_H = 4096;
  unsigned int viewportWidth = 1600;
  unsigned int viewportHeight = 900;
  unsigned int depthFBO{};
  unsigned int depthTex{};
  Material shadowMat;

  // unsigned int camUBO{};
  // unsigned int actorUBO{};
  unsigned int sceneUBO{};
  
  std::unordered_map<std::string, Material*> materials{};
  std::vector<Light> lights{};
  std::vector<Actor> actors{};
  DirectionalLight dLight;
  PhysicsEngine physics;
  Camera camera;
  Skybox skybox;
  Material* mainMat{};
  // Material shadowMat;
  // unsigned int depthFBO{};
  // unsigned int depthTex{};

  void Initialize();

  public:
  Scene();
  Camera* CamPtr();
  void AddLight(Light light);
  void AddActor(Actor actor);
  void AddDirLight(DirectionalLight dirLight);
  void SetViewport(unsigned int width, unsigned int height);
  void ProcessPhysics();
  void UpdateUBO();
  void DrawScene();

  float time{};
};

#endif
