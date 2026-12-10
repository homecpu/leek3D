#ifndef PARTICLE_EMITTER_H
#define PARTICLE_EMITTER_H

#include <vector>
#include <glm/glm.hpp>
#include "material.h"

struct Particle
{
  glm::vec3 position{};
  glm::vec3 velocity{};
  glm::vec4 color{};
  float lifeTime{};

  Particle()
  : position(glm::vec3(0.0f)), velocity(glm::vec3(0.0f)), color(glm::vec4(0.0f)), lifeTime(0.0f)
  {}

  Particle(glm::vec3 pos, glm::vec3 v, glm::vec4 col, float life)
  : position(pos), velocity(v), color(col), lifeTime(life)
  {}
};

class Material;

class ParticleEmitter
{
  private:
  Material material;
  glm::vec3 position{};
  std::vector<Particle> particles{};
  int lastUsedParticle{};

  void Initialize();
  // int UnusedParticle();
  // void RespawnParticle(Particle& particle);

  public:
  unsigned int particleCount{100};
    
  ParticleEmitter();
  void ProcessParticles();
  void Draw();
  glm::vec3 Position();
};

#endif
