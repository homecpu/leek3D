#include <iostream>
#include <glad/glad.h>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include "stb_image.h"

#include "model.h"
#include "mesh.h"
#include "material.h"

Model::Model()
{
  matPath = "../res/models/cube/Cube.obj";
  LoadModel("../res/models/cube/Cube.obj");
}

Model::Model(std::string path)
{
  matPath = "../res/models/cube/Cube.obj";
  LoadModel(path);
}

Model::Model(std::string modelPath, std::string inMatPath)
{
  matPath = inMatPath;
  LoadModel(modelPath);
}

Model::~Model()
{
  // delete material;
}

// Model::Model(Material* mat)
// : material(mat)
// {
//   LoadModel("../res/models/cube/Cube.obj");
// }


// Material* Model::GetMaterial()
// {
//   return material;
// }

std::string Model::GetMaterial()
{
  return matPath;
}

void Model::SetMaterial(std::string inPath)
{
  matPath = inPath;
}

std::vector<Texture> Model::Textures()
{
  return loadedTextures;
}

// void Model::AddShadowMap(unsigned int tex)
// {
//   for(int i = 0; i < meshes.size(); i++)
//     meshes[i].AddShadowMap(tex);
// }

// void Model::Draw()
// {
//   if(!material){
//     std::cerr << "No material assigned to model." << '\n';
//     return;
//   }

//   for(int i = 0; i < meshes.size(); i++)
//     meshes[i].DrawMesh(*material);
// }

void Model::Draw(Material &material)
{
  for(int i = 0; i < meshes.size(); i++)
    meshes[i].DrawMesh(material);
}

void Model::LoadModel(std::string path)
{
  Assimp::Importer importer{};
  const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);
  if(!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode){
    std::cerr << "ERROR::ASSIMP::" << importer.GetErrorString() << std::endl;
    return;
  }

  directory = path.substr(0, path.find_last_of('/'));
  ProcessNode(scene->mRootNode, scene);
}

void Model::ProcessNode(aiNode* node, const aiScene* scene)
{
  // Process all the node's meshes.
  for(int i = 0; i < node->mNumMeshes; i++){
    unsigned int meshIndex = node->mMeshes[i];
    aiMesh* aMesh = scene->mMeshes[meshIndex];
    Mesh mesh = ProcessMesh(aMesh, scene);
    meshes.push_back(mesh);
  }

  // Process node children, if any.
  for(int i = 0; i < node->mNumChildren; i++)
    ProcessNode(node->mChildren[i], scene);
}

Mesh Model::ProcessMesh(aiMesh* mesh, const aiScene* scene)
{
  std::vector<Vertex> vertices{};
  std::vector<unsigned int> indices{};
  std::vector<Texture> textures{};
  
  // Vertices
  for(int i = 0; i < mesh->mNumVertices; i++){
    Vertex vertex;
    
    // Position.
    glm::vec3 pos{};
    pos.x = mesh->mVertices[i].x;
    pos.y = mesh->mVertices[i].y;
    pos.z = mesh->mVertices[i].z;

    // Normals.
    glm::vec3 norm{};
    norm.x = mesh->mNormals[i].x;
    norm.y = mesh->mNormals[i].y;
    norm.z = mesh->mNormals[i].z;

    // Texture coordinates.
    glm::vec2 coords{};
    if(mesh->mTextureCoords[0]){
      coords.x = mesh->mTextureCoords[0][i].x;
      coords.y = mesh->mTextureCoords[0][i].y;
    }

    vertex.position = pos;
    vertex.normal = norm;
    vertex.texcoord = coords;
    vertices.push_back(vertex);
  }
  
  // Indices.
  for(int i = 0; i < mesh->mNumFaces; i++){
    aiFace face = mesh->mFaces[i];
    for(int j = 0; j < face.mNumIndices; j++)
      indices.push_back(face.mIndices[j]);
  }

  // Material.
  if(mesh->mMaterialIndex >= 0){
    aiMaterial* mat = scene->mMaterials[mesh->mMaterialIndex];
    std::vector<Texture> diffMaps = LoadTextures(mat, aiTextureType_DIFFUSE, "diffuse");
    std::vector<Texture> specMaps = LoadTextures(mat, aiTextureType_SPECULAR, "specular");
    textures.insert(textures.end(), diffMaps.begin(), diffMaps.end());
    textures.insert(textures.end(), specMaps.begin(), specMaps.end());
  }

  return Mesh(vertices, indices, textures);
}

std::vector<Texture> Model::LoadTextures(aiMaterial* mat, aiTextureType type, std::string name)
{
  std::vector<Texture> textures{};
  for(int i = 0; i < mat->GetTextureCount(type); i++){
    aiString str;
    Texture tex{};
    mat->GetTexture(type, i, &str);
    bool skip = false;

    // If material already loaded, don't load again.
    for(int j = 0; j < loadedTextures.size(); j++){
      if(std::strcmp(loadedTextures[j].path.data(), str.C_Str()) == 0){
        textures.push_back(loadedTextures[j]);
        skip = true;
        break;
      }
    }

    if(skip)
      continue;
    
    tex.id = LoadTexFile(str.C_Str());
    tex.type = name;
    tex.path = str.C_Str();
    textures.push_back(tex);
    loadedTextures.push_back(tex);
  }

  return textures;
}

unsigned int Model::LoadTexFile(const char* path)
{  
  std::string fileName = std::string(path);
  fileName = directory + '/' + fileName;

  int width, height, channels;
  unsigned char* data = stbi_load(fileName.c_str(), &width, &height, &channels, 0);
  if(!data){
    std::cerr << "ERROR::STBI: Failed to load image data at " << fileName << '\n';
    return 1;
  }

  GLenum format{};
  if(channels == 4)
    format = GL_RGBA;
  else if(channels == 3)
    format = GL_RGB;
  else if(channels == 1)
    format = GL_RED;

  unsigned int texID{};
  glGenTextures(1, &texID);
  glBindTexture(GL_TEXTURE_2D, texID);
  glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
  glGenerateMipmap(GL_TEXTURE_2D);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glBindTexture(GL_TEXTURE_2D, 0);

  stbi_image_free(data);
  return texID;
}
