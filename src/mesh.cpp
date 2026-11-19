#include <iostream>
#include <glad/glad.h>
#include "mesh.h"
#include "leekdefaults.h"

Mesh::Mesh()
{
  Initialize("");
  material = Material("../src/shaders/unlit.glsl");
}

Mesh::Mesh(const char* path)
{
  Initialize(path);
}

Mesh::Mesh(std::string path)
{
  Initialize(path);
}

void Mesh::LoadDefault()
{
  glBufferData(GL_ARRAY_BUFFER, Meshes::PlainTri::size, Meshes::PlainTri::vertices, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)(0));
  // glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(0));
  // glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(0);
  // glEnableVertexAttribArray(1);
}

void Mesh::LoadGLTF(cgltf_data* data)
{
  // load stuff
}

void Mesh::Initialize(std::string path)
{
  unsigned int vbo{};
  
  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);
  glBindVertexArray(vao);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);

  // If path is empty, load default cube. Else, load asset using cglTF.
  if(path == ""){
    LoadDefault();
  }
  else{
    cgltf_options options{};
    cgltf_data* data = NULL;
    cgltf_result result = cgltf_parse_file(&options, path.c_str(), &data);
    if(result != cgltf_result_success){
      std::cerr << "Failed to load mesh at: " << path << '\n';
      LoadDefault();
    }
    else{
      LoadGLTF(data);
      cgltf_free(data);
    }
  }

  glBindVertexArray(0);
}

void Mesh::DrawMesh()
{
  material.UseMaterial();
  glBindVertexArray(vao);
  glDrawArrays(GL_TRIANGLES, 0, 3);
}
