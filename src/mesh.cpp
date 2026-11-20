#include <iostream>
#include <glad/glad.h>
#include "mesh.h"
#include "material.h"
#include "leekdefaults.h"

Mesh::Mesh()
{
  
}

Mesh::Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures)
: vertices(vertices), indices(indices), textures(textures)
{
  Initialize();
}

void Mesh::LoadDefault()
{
  glBufferData(GL_ARRAY_BUFFER, Meshes::PlainTri::size, Meshes::PlainTri::vertices, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)(0));
  glEnableVertexAttribArray(0);
}

void Mesh::Initialize()
{
  // Buffer data.
  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);
  glBindVertexArray(vao);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

  // Indices.
  glGenBuffers(1, &ebo);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

  // Vertex attributes.
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(0));
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(offsetof(Vertex, normal)));
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(offsetof(Vertex, texcoord)));
  glEnableVertexAttrib(0);
  glEnableVertexAttrib(1);
  glEnableVertexAttrib(2);

  glBindVertexArray(0);
}

void Mesh::DrawMesh(Material &material)
{
  unsigned int nDiff = 1;
  unsigned int nSpec = 1;

  // Bind textures and set tex uniforms.
  for(int i = 0; i < textures.size(); i++){
    glActiveTexture(GL_TEXTURE0 + i);
    string number{};
    string name = textures[i].type;

    if(name == "diffuse")
      number = std::to_string(nDiff++);
    else if(name == "specular")
      number = std::to_string(nSpec++);

    glBindTexture(GL_TEXTURE0 + i, textures[i].id);
    material.SetInt(("material." + name + number).c_str(), i);
  }

  glActiveTexture(GL_TEXTURE0);

  // Draw mesh.
  glBindVertexArray(vao);
  glBindElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
  glBindVertexArray(0);
}
