#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "leekdefaults.h"
#include "stb_image.h"
#include "cgltf.h"

#include "window.h"
#include "material.h"

void Keyboard(GLFWwindow* window, int key, int scancode, int action, int mods);
void FramebufferResize(GLFWwindow* window, int width, int height);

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

  // Load, compile, and link shader program.
  // unsigned int vertShader = glCreateShader(GL_VERTEX_SHADER);
  // unsigned int fragShader = glCreateShader(GL_FRAGMENT_SHADER);
  
  // TODO: Make mesh class
  // Add meshes.
  unsigned int vao, vbo;
  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);
  glBindVertexArray(vao);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, Meshes::PlainTri::size, Meshes::PlainTri::vertices, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)(0));
  glEnableVertexAttribArray(0);
  glBindVertexArray(0);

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
