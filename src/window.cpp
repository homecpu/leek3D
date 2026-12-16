#include <iostream>
#include "window.h"

Window::Window(const char* title, unsigned int width, unsigned int height)
: title(title), width(width), height(height)
{
  std::cout << "make window";
  Initialize();
}

void Window::Initialize()
{
  std::cout << "make window";
  if(!glfwInit()){
    std::cerr << "Failed to initialize glfw." << std::endl;
    return;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  
  window = glfwCreateWindow(width, height, title, NULL, NULL);
  if(!window){
    std::cerr << "Failed to create GLFW window." << std::endl;
    return;
  }

  glfwMakeContextCurrent(window);
}

void Window::PollEvents()
{
  glfwPollEvents();
}

void Window::SwapBuffers()
{
  glfwSwapBuffers(window);
}

void Window::CloseWindow()
{
  glfwSetWindowShouldClose(window, true);
}

bool Window::GetClosing()
{
  return glfwWindowShouldClose(window);
} 

GLFWwindow* Window::WindowPtr()
{
  return window;
}

Window::~Window()
{
  glfwTerminate();
}
