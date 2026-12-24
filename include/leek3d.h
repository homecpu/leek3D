#ifndef LEEK3D_H
#define LEEK3D_H

class Scene;

class Leek3D
{
  private:
  Scene* scene{};
  
  public:
  void Start();
  void Close();
};

#endif
