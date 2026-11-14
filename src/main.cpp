#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"
#include "cgltf.h"

#include "window.h"

void Keyboard(GLFWwindow* window, int key, int scancode, int action, int mods);
void FramebufferResize(GLFWwindow* window, int width, int height);

int main()
{
  std::cout << "Hello, computer!" << std::endl;
  
  Window window("leek3D", 1600, 900);

  // Initialize glad.
  if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
    std::cerr << "Failed to initialize glad. Aborting." << std::endl;
    return -1;
  }

  // Register callbacks.
  glfwSetKeyCallback(window.WindowPtr(), Keyboard);
  glfwSetFramebufferSizeCallback(window.WindowPtr(), FramebufferResize);

  // Initialize OpenGL viewport.
  int width, height;
  glfwGetFramebufferSize(window.WindowPtr(), &width, &height);
  glViewport(0, 0, width, height);

  glClearColor(0.35f, 0.35f, 0.35f, 1.0f);

  glEnable(GL_DEPTH_TEST);

  while(!window.GetClosing())
  {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    window.PollEvents();
    
    window.SwapBuffers();    
  }
  
  return 0;
}

void Keyboard(GLFWwindow* window, int key, int scancode, int action, int mods)
{
  std::cout << "Key pressed" << '\n';
}

void FramebufferResize(GLFWwindow* window, int width, int height)
{
  std::cout << "Framebuffer resized" << '\n';
}
