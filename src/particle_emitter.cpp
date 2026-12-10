#include "particle_emitter.h"

ParticleEmitter::ParticleEmitter()
{}

void ParticleEmitter::Initialize()
{
  material = Material("../src/shaders/particle.glsl");
  for(int i = 0; i < particleCount; i++)
    particles.push_back(Particle());
}

// int ParticleEmitter::UnusedParticle()
// {
//   // Search from last used.
//   for(int i = lastUsedParticle; i < particleCount; i++){
//     if(particles[i].lifeTime <= 0.0f){
//       lastUsedParticle = i;
//       return i;
//     }
//   }

//   // If not found, search linearly.
//   for(int i = 0; i < lastUsedParticle; i++){
//     if(particles[i].lifeTime <= 0.0f){
//       lastUsedParticle = i;
//       return i;
//     }
//   }

//   // Override first particle if all others are alive.
//   lastUsedParticle = 0;
//   return 0;
// }

void ParticleEmitter::ProcessParticles()
{
  unsigned int newParticles = 2;
  // Add new particles.
  for(int i = 0; i < newParticles; i++){
    int unusedParticle = UnusedParticle();
    RespawnParticle(particles[unusedParticle]);
  }

  // Update all particles.
  for(int i = 0; i < particleCount; i++){
    Particle &p = particles[i];
    p.lifeTime -= deltaTime;
    if(p.lifeTime > 0.0f){
      p.position += p.velocity * deltaTime;
      p.color.a -= deltaTime * 2.5f;
    }
  }
}
