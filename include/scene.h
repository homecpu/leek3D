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

// class Actor;
// class Model;
// class Light;
// class DirectionalLight;

class Scene
{
  protected:
  const unsigned int SHADOW_W = 4096;
  const unsigned int SHADOW_H = 4096;
  unsigned int viewportWidth = 1600;
  unsigned int viewportHeight = 900;
  
  std::unordered_map<std::string, Material*> materials{};
  std::vector<Light> lights{};
  std::vector<Actor> actors{};
  PhysicsEngine physics;
  Camera camera;
  Skybox skybox;
  DirectionalLight dLight;
  Material shadowMat;
  unsigned int depthFBO{};
  unsigned int depthTex{};

  void Initialize();

  //////////////////////////////////////
  // This data is a hack for demonstrating
  // the scene graph, and will be
  // excluded after refactor.
  //////////////////////////////////////

  Actor parent;
  std::vector<Actor> children;
  float radius = 7.0f;
  
  public:
  Scene();
  Camera* CamPtr();
  void AddActor(Actor actor);
  void AddLight(Light light);
  void AddDirLight(DirectionalLight dirLight);
  void SetViewport(unsigned int width, unsigned int height);
  void ProcessPhysics();
  void DrawScene();

  float time{};
};

#endif
