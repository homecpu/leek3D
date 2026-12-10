#ifndef SCENE_H
#define SCENE_H

#include <vector>
#include "light.h"
#include "camera.h"
#include "actor.h"
#include "material.h"
#include "skybox.h"
#include "physics_engine.h"

#include "directional_light.h"

class Model;

class Scene
{
  protected:
  const unsigned int SHADOW_W = 4096;
  const unsigned int SHADOW_H = 4096;
  unsigned int viewportWidth = 1600;
  unsigned int viewportHeight = 900;
  
  PhysicsEngine physics;
  Camera camera;
  Skybox skybox;
  DirectionalLight dLight;
  Material shadowMat;
  std::vector<Actor> actors{};
  std::vector<Light> lights{};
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
