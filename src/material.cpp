#include <iostream>
#include <fstream>
#include <glad/glad.h>
#include "material.h"

Material::Material(const char* path)
{
  LoadShader(path);
}

Material::Material(std::string path)
{
  LoadShader(path.c_str());
}

void Material::LoadShader(const char* path)
{
  std::ifstream file(path);
  if(!file.is_open()){
    std::cerr << "Failed to open shader at: " << path << '\n';
    return;
  }
  
  std::string line{};
  std::string vsrc{};
  std::string fsrc{};
  std::string* current = &vsrc;

  while(!file.eof())
  {
    std::getline(file, line);
    if(line == "--VERTEX--")
      continue;

    if(line == "--FRAGMENT--"){
      current = &fsrc;
      continue;
    }

    current->append(line + '\n');
  }

  Compile(vsrc.c_str(), fsrc.c_str());
}

void Material::Compile(const char* vertex, const char* fragment)
{
  unsigned int vert = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vert, 1, &vertex, NULL);
  glCompileShader(vert);

  unsigned int frag = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(frag, 1, &fragment, NULL);
  glCompileShader(frag);

  // Check compilation status.
  int shaderStatus{};
  char info[512];

  glGetShaderiv(vert, GL_COMPILE_STATUS, &shaderStatus);
  if(!shaderStatus){
    glGetShaderInfoLog(vert, 512, NULL, info);
    std::cerr << "ERROR::SHADER::VERTEX::COMPILATION_FAILED:\n" << info << '\n';
    return;
  }

  glGetShaderiv(frag, GL_COMPILE_STATUS, &shaderStatus);
  if(!shaderStatus){
    glGetShaderInfoLog(frag, 512, NULL, info);
    std::cerr << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED:\n" << info << '\n';
    return;
  }

  shader = glCreateProgram();
  glAttachShader(shader, vert);
  glAttachShader(shader, frag);
  glLinkProgram(shader);

  glDeleteShader(vert);
  glDeleteShader(frag);
}

void Material::UseMaterial()
{
  glUseProgram(shader);
}
