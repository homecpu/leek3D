#include <iostream>
#include <glad/glad.h>
#include "skybox.h"
#include "stb_image.h"
#include "leekdefaults.h"

Skybox::Skybox()
{
  faces = {
    "right.png",
    "left.png",
    "top.png",
    "bottom.png",
    "front.png",
    "back.png"
  };

  Initialize("../res/textures/sky");
}

Skybox::Skybox(const char* path)
{
  faces = {
    "right.png",
    "left.png",
    "top.png",
    "bottom.png",
    "front.png",
    "back.png"
  };

  Initialize(path);
}

Skybox::Skybox(std::string path)
{
  faces = {
    "right.png",
    "left.png",
    "top.png",
    "bottom.png",
    "front.png",
    "back.png"
  };

  Initialize(path);
}

Material* Skybox::GetMaterial()
{
  return &material;
}

void Skybox::Initialize(std::string path)
{
  // Material.
  material = Material("../src/shaders/skybox.glsl");
  material.UseMaterial();
  
  // Textures.  
  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_CUBE_MAP, texture);
  
  int width, height, channels;
  unsigned char* data{};
  for(int i = 0; i < faces.size(); i++){
    std::string directory = path + '/' + faces[i];
    data = stbi_load(directory.c_str(), &width, &height, &channels, 0);
    if(!data){
      std::cerr << "ERROR::SKYBOX: Unable to load image data at " << directory << '\n';
      stbi_image_free(data);
      return;
    }

    glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X +i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
  }

  stbi_image_free(data);

  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);


  // Vertices.
  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);
  glBindVertexArray(vao);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, Meshes::Skybox::size, Meshes::Skybox::vertices, GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)(0));
  glEnableVertexAttribArray(0);

  glBindVertexArray(0);
}

void Skybox::SetTransform(glm::mat4 V, glm::mat4 P)
{
  glm::mat4 view = glm::mat4(glm::mat3(V));
  material.UseMaterial();
  material.SetMat4("view", view);
  material.SetMat4("projection", P);
}

void Skybox::Draw()
{
  glDepthMask(GL_FALSE);
  material.UseMaterial();

  glBindVertexArray(vao);
  glBindTexture(GL_TEXTURE_CUBE_MAP, texture);
  glDrawArrays(GL_TRIANGLES, 0, Meshes::Skybox::length);
  glBindVertexArray(0);
  glDepthMask(GL_TRUE);
}
