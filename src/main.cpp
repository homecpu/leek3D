#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "camera.h"
#include "window.h"
#include "actor.h"

/*
  TODO:
  Load mesh data using Assimp.
  Skybox.
  Scene graph.
  AABB collision detection.
  Particle System.
*/

void Keyboard(GLFWwindow* window, int key, int scancode, int action, int mods);
void FramebufferResize(GLFWwindow* window, int width, int height);
void ProcessInput(GLFWwindow* window);

namespace global
{
  Camera camera{};
  glm::mat4 projection{};
}

int main()
{
  std::cout << "Hello, computer!" << '\n';
  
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

  Actor actor{};

  glClearColor(0.35f, 0.35f, 0.35f, 1.0f);

  glEnable(GL_DEPTH_TEST);

  while(!window.GetClosing())
  {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    window.PollEvents();
    ProcessInput(window.WindowPtr());

    actor.Draw();
    
    window.SwapBuffers();    
  }
  
  return 0;
}

void ProcessInput(GLFWwindow* window)
{
  static float prevTime{};
  float frameTime = glfwGetTime();
  float deltaTime = frameTime - prevTime;
  prevTime = frameTime;
  
  // Camera movement.
  glm::vec3 velocity{};

  if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    velocity.z += 1.0f;
  if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    velocity.z -= 1.0f;
  if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    velocity.x += 1.0f;
  if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    velocity.x -= 1.0f;
  if(glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    velocity.y += 1.0f;
  if(glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    velocity.y -= 1.0f;

  glm::vec3 speed = deltaTime * velocity;
  global::camera.Move(speed);
}

void Keyboard(GLFWwindow* window, int key, int scancode, int action, int mods)
{
  std::cout << "Key pressed" << '\n';
  if(key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);
}

void FramebufferResize(GLFWwindow* window, int width, int height)
{
  std::cout << "Framebuffer resized" << '\n';
}
