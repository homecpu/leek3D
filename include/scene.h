#ifndef SCENE_H
#define SCENE_H

#include <vector>
#include "light.h"
#include "camera.h"
#include "actor.h"
#include "material.h"
#include "skybox.h"

#include "directional_light.h"

class Model;

class Scene
{
  protected:
  Camera camera;
  Skybox skybox;
  DirectionalLight dLight;
  std::vector<Actor> actors{};
  std::vector<Light> lights{};
  void Initialize();

  public:
  Scene();
  Camera* CamPtr();
  void AddActor(Actor actor);
  void AddLight(Light light);
  void AddDirLight(DirectionalLight dirLight);
  void DrawScene();
};

#endif
