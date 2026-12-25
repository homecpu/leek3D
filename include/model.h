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
  std::string matPath{};

  void LoadModel(std::string path);
  void ProcessNode(aiNode* node, const aiScene* scene);
  Mesh ProcessMesh(aiMesh* mesh, const aiScene* scene);
  std::vector<Texture> LoadTextures(aiMaterial* mat, aiTextureType type, std::string typeName);
  unsigned int LoadTexFile(const char* path);

  public:
  // Material* material{};
    
  Model();
  Model(std::string path);
  Model(std::string modelPath, std::string inMatPath);
  ~Model();
  std::string GetMaterial();
  void SetMaterial(std::string path);
  // Model(Material* mat);
  // Model(std::string path, Material* mat);
  // void Draw();
  void Draw(Material &material);
  // void AddShadowMap(unsigned int tex);
  // Material* GetMaterial();
  std::vector<Texture> Textures();
};

#endif
