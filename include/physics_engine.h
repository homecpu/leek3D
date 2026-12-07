#ifndef PHYSICS_ENGINE_H
#define PHYSICS_ENGINE_H

// #include <vector>

class Collider;
class ColliderPlane;
class ColliderSphere;

class PhysicsEngine
{
  private:
  // std::vector<Collider> colliders{};

  public:
  PhysicsEngine();
  bool TestSpherePlane(ColliderSphere sphere, ColliderPlane plane);
  bool TestSphereSphere(ColliderSphere sphere1, ColliderSphere sphere2);
};

#endif
