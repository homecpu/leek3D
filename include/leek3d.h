#ifndef LEEK3D_H
#define LEEK3D_H

class Window;
class Scene;

class Leek3D
{
  private:
  Window* window{};
  Scene* scene{};
  
  public:
  void Start();
  void Close();
};

#endif
