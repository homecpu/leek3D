#ifndef SKYBOX_H
#define SKYBOX_H

class Skybox
{
  private:
  void Initialize(const char* path);

  public:
  Skybox();
  Skybox(const char* path);
  void Draw();
};

#endif
