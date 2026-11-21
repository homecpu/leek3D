#include <iostream>
#include <glad/glad.h>
#include "mesh.h"
#include "material.h"
#include "leekdefaults.h"

// Mesh::Mesh()
// {
//   LoadDefault();
// }

Mesh::Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures)
: vertices(vertices), indices(indices), textures(textures)
{
  Initialize();
}

// void Mesh::LoadDefault()
// {
//   // Vertices.
//   int index = 0;
//   std::vector<Vertex> verts(Meshes::DefaultCube::length);
//   for(int i = 0; i < verts.size(); i++)
//   {
//     verts[i].position.x = Meshes::DefaultCube::vertices[index];
//     verts[i].position.y = Meshes::DefaultCube::vertices[index +1];
//     verts[i].position.z = Meshes::DefaultCube::vertices[index +2];

//     verts.[i].normal.x = Meshes::DefaultCube::vertices[index +3]; 
//     verts.[i].normal.y = Meshes::DefaultCube::vertices[index +4];
//     verts.[i].normal.z = Meshes::DefaultCube::vertices[index +5];
    
//     verts[i].texcoord.x = Meshes::DefaultCube:vertices[index +6];
//     verts[i].texcoord.y = Meshes::DefaultCube:vertices[index +7];

//     index += 8;
//   }

//   vertices = verts;

//   // Indices.
  
// }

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
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glEnableVertexAttribArray(2);

  glBindVertexArray(0);
}

void Mesh::DrawMesh(Material &material)
{
  unsigned int nDiff = 1;
  unsigned int nSpec = 1;

  // Bind textures and set tex uniforms.
  for(int i = 0; i < textures.size(); i++){
    glActiveTexture(GL_TEXTURE0 + i);
    std::string number{};
    std::string name = textures[i].type;

    if(name == "diffuse")
      number = std::to_string(nDiff++);
    else if(name == "specular")
      number = std::to_string(nSpec++);

    glBindTexture(GL_TEXTURE0 + i, textures[i].id);
    material.SetInt(("material." + name + number).c_str(), i);
  }

  // glActiveTexture(GL_TEXTURE0);

  // Draw mesh.
  material.UseMaterial();
  glBindVertexArray(vao);
  glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
  glBindVertexArray(0);
}
