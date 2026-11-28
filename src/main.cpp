#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "window.h"
#include "camera.h"
#include "skybox.h"
#include "actor.h"
#include "directional_light.h"

/*
  TODO:
  Shadows.
  Scene graph.
  AABB collision detection.
  Particle System.

  Move texture loading from model to material class.
  Remove model requirement from actor.
  Make lights inherit from actor.
*/

void Keyboard(GLFWwindow* window, int key, int scancode, int action, int mods);
void FramebufferResize(GLFWwindow* window, int width, int height);
void ProcessInput(GLFWwindow* window);
void MouseLook(GLFWwindow* window, double x, double y);

namespace global
{
  Camera camera{};
  float aspect = 1600.0f / 900.0f;
  glm::mat4 projection{};
}

namespace input
{
  float prevX = 400.0f;
  float prevY = 300.0f;
  float sensitivity = 0.1f;
  bool mouseFocused = true;
}

int main()
{
  std::cout << "Welcome to leek3D!" << '\n';
  
  Window window("leek3D", 1600, 900);

  // Initialize glad.
  if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
    std::cerr << "Failed to initialize glad. Aborting." << std::endl;
    return -1;
  }

  // Register callbacks.
  glfwSetKeyCallback(window.WindowPtr(), Keyboard);
  glfwSetFramebufferSizeCallback(window.WindowPtr(), FramebufferResize);
  glfwSetCursorPosCallback(window.WindowPtr(), MouseLook);

  // Initialize OpenGL viewport.
  int width, height;
  glfwGetFramebufferSize(window.WindowPtr(), &width, &height);
  glViewport(0, 0, width, height);

  Actor actor{};
  Actor ground{};
  Skybox skybox{};
  DirectionalLight dLight{};

  actor.AddMaterial("../src/shaders/lit_tex.glsl");
  actor.AddDirLight(dLight);
  ground.AddModel("../res/models/ground/ground.obj");

  glClearColor(0.35f, 0.35f, 0.35f, 1.0f);

  glEnable(GL_DEPTH_TEST);

  while(!window.GetClosing())
  {
    glClear(GL_DEPTH_BUFFER_BIT);
    window.PollEvents();
    ProcessInput(window.WindowPtr());
    
    global::projection = glm::perspective(glm::radians(60.0f), global::aspect, 0.1f, 100.0f);

    skybox.SetTransform(global::camera.GetView(), global::projection);
    skybox.Draw();

    actor.SetCamPos(global::camera.Position());

    glm::mat4 M = glm::mat4(1.0f);
    glm::mat3 N = glm::mat3(1.0f);
    M = glm::translate(M, glm::vec3(0.0f, -1.0f, 0.0f)); 
    N = glm::transpose(glm::inverse(M));

    ground.SetTransform(M, global::camera.GetView(), global::projection);
    ground.Draw();
    
    M = glm::translate(M, glm::vec3(3.0f, 2.0f, 0.0f));
    N = glm::transpose(glm::inverse(M));
    actor.SetTransform(M, global::camera.GetView(), global::projection);
    actor.SetNorm(N);
    actor.Draw();
    
    M = glm::translate(M, glm::vec3(-3.0f, 2.0f, -5.0f));
    N = glm::transpose(glm::inverse(M));
    actor.SetTransform(M, global::camera.GetView(), global::projection);
    actor.SetNorm(N);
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
    velocity.x -= 1.0f;
  if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    velocity.x += 1.0f;
  if(glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    velocity.y += 1.0f;
  if(glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    velocity.y -= 1.0f;

  glm::vec3 speed = deltaTime * velocity;
  global::camera.Move(speed);
}

void MouseLook(GLFWwindow* window, double x, double y)
{
  if(!input::mouseFocused){
    input::prevX = x;
    input::prevY = y;
  }

  float xOffset = x - input::prevX;
  float yOffset = y - input::prevY;
  input::prevX = x;
  input::prevY = y;

  xOffset *= input::sensitivity;
  yOffset *= input::sensitivity;
  if(input::mouseFocused)
    global::camera.Rotate(xOffset, yOffset);
}

void Keyboard(GLFWwindow* window, int key, int scancode, int action, int mods)
{
  if(key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);
}

void FramebufferResize(GLFWwindow* window, int width, int height)
{
  glViewport(0, 0, width, height);
  global::aspect = (float)width / (float)height;
}
