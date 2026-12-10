#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "window.h"
#include "camera.h"
#include "actor.h"
#include "scene.h"

#include "collider_plane.h"
#include <vector>

/*
  TODO:
  AABB collision detection.
  Particle System.

  Move texture loading from model to material class.
  Remove model requirement from actor.
  Make lights inherit from actor.
  Rework shadow system.
*/

void Keyboard(GLFWwindow* window, int key, int scancode, int action, int mods);
void FramebufferResize(GLFWwindow* window, int width, int height);
void ProcessInput(GLFWwindow* window);
void MouseLook(GLFWwindow* window, double x, double y);

namespace global
{
  Scene* scene{};
  Camera* camera{};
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
  glfwSetInputMode(window.WindowPtr(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  // Initialize OpenGL viewport.
  int width, height;
  glfwGetFramebufferSize(window.WindowPtr(), &width, &height);
  glViewport(0, 0, width, height);

  Actor actor{};
  Actor ground{};
  Scene scene{};
  global::scene = &scene;
  global::camera = scene.CamPtr();

  ColliderPlane collider{};

  actor.AddMaterial("../src/shaders/lit_tex.glsl");
  ground.AddModel("../res/models/ground/ground.obj");
  ground.AddMaterial("../src/shaders/lit_shadows.glsl");
  ground.AddChild(&actor);
  actor.SetPosition(glm::vec3(3.0f, 1.0f, 0.0f));
  scene.AddActor(actor);
  actor.SetPosition(glm::vec3(0.0f, 2.0f, -5.0f));
  scene.AddActor(actor);
  ground.SetPosition(glm::vec3(0.0f, -10.0f, 0.0f));
  ground.collider = &collider;
  scene.AddActor(ground);

  // Set up scene graph demo.
  // Actor parent;
  // parent.SetPosition(glm::vec3(0.0f, 10.0f, 0.0f));

  // float radius = 4.0f;
  // float angle = 0.0f;
  
  // std::vector<Actor> children;
  // for(int i = 0; i < 5; i++){
  //   Actor child;
  //   float x = radius * glm::cos(angle);
  //   float z = radius * glm::sin(angle);
  //   glm::vec3 position = glm::vec3(x, 0.0f, z);
  //   children.push_back(child);
  //   angle += 72.0f;
  // }

  // for(Actor actor : children)
  //   parent.AddChild(&actor);

  // scene.AddActor(parent);
  

  glClearColor(0.35f, 0.35f, 0.35f, 1.0f);

  glEnable(GL_DEPTH_TEST);

  while(!window.GetClosing())
  {
    window.PollEvents();
    ProcessInput(window.WindowPtr());
    
    scene.ProcessPhysics();
    scene.DrawScene();  
   
    window.SwapBuffers();
  }

  global::camera = nullptr;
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
  global::camera->Move(speed);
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
    global::camera->Rotate(xOffset, yOffset);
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
  global::scene->SetViewport(width, height);
}
