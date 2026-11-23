#ifndef WINDOW_H
#define WINDOW_H

#include <GLFW/glfw3.h>

class Window
{
  private:
  unsigned int width, height;
  GLFWwindow* window{};
  const char* title{};
  void Initialize();

  public:
  Window(const char* title, unsigned int width, unsigned int height);
  void PollEvents();
  void SwapBuffers();
  void CloseWindow();
  bool GetClosing();
  GLFWwindow* WindowPtr();
  ~Window();
};

#endif
