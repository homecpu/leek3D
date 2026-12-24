#ifndef MODEL_H
#define MODEL_H

#include <string>
#include <vector>
#include <assimp/scene.h>
#include "mesh.h"

class Material;

class Model
{
  private:
  std::string directory{};
  std::vector<Mesh> meshes{};
  std::vector<Texture> loadedTextures{};

  void LoadModel(std::string path);
  void ProcessNode(aiNode* node, const aiScene* scene);
  Mesh ProcessMesh(aiMesh* mesh, const aiScene* scene);
  std::vector<Texture> LoadTextures(aiMaterial* mat, aiTextureType type, std::string typeName);
  unsigned int LoadTexFile(const char* path);

  public:
  Material* material{};
    
  Model();
  Model(std::string path);
  Model(Material* mat);
  Model(std::string path, Material* mat);
  ~Model();
  void Draw();
  void Draw(Material &material);
  void AddShadowMap(unsigned int tex);
  Material* GetMaterial();
};

#endif
