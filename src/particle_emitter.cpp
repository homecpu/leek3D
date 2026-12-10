#include "particle_emitter.h"

ParticleEmitter::ParticleEmitter()
{}

void ParticleEmitter::Initialize()
{
  material = Material("../src/shaders/particle.glsl");
  for(int i = 0; i < particleCount; i++)
    particles.push_back(Particle());
}

void ParticleEmitter::ProcessParticles()
{
  unsigned int newParticles = 2;
}
