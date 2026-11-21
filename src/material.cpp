#include <iostream>
#include <fstream>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "material.h"

Material::Material()
{
  LoadShader("../src/shaders/unlit_tex.glsl");
}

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

void Material::SetInt(const char* name, int value)
{
  glUniform1i(glGetUniformLocation(shader, name), value);
}

void Material::SetFloat(const char* name, float value)
{
  glUniform1f(glGetUniformLocation(shader, name), value);
}

void Material::SetVec3(const char* name, float x, float y, float z)
{
  glUniform3f(glGetUniformLocation(shader, name), x, y, z);
}

void Material::SetVec3(const char* name, glm::vec3 value)
{
  glUniform3fv(glGetUniformLocation(shader, name), 1, glm::value_ptr(value));
}

void Material::SetMat3(const char* name, glm::mat3 value)
{
  glUniformMatrix3fv(glGetUniformLocation(shader, name), 1, GL_FALSE, glm::value_ptr(value));
}

void Material::SetMat4(const char* name, glm::mat4 value)
{
  glUniformMatrix4fv(glGetUniformLocation(shader, name), 1, GL_FALSE, glm::value_ptr(value));
}
