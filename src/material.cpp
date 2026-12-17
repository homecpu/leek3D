#include <iostream>
#include <fstream>
#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "stb_image.h"
#include "material.h"

#include "light.h"
#include "directional_light.h"
#include "point_light.h"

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

void Material::AddTexture(unsigned int id, std::string type)
{
  Texture tex;
  tex.id = id;
  tex.type = type;
  tex.path = "";
  textures.push_back(tex);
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

void Material::SetFilter(TexFilter inFilter)
{
  filter = inFilter;

  if(filter == TexFilter::Nearest){
    for(int i = 0; i < textures.size(); i++){
      glBindTexture(GL_TEXTURE_2D, textures[i].id);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
      glBindTexture(GL_TEXTURE_2D, 0);
    }
  }
  
  else if(filter == TexFilter::Linear){
    for(int i = 0; i < textures.size(); i++){
      glBindTexture(GL_TEXTURE_2D, textures[i].id);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
      glBindTexture(GL_TEXTURE_2D, 0);
    }
  }

  else std::cerr << "Filter option not recognized" << '\n';
}

void Material::BindMeshTextures(std::vector<Texture> inTex)
{
  unsigned int nDiff = 1;
  unsigned int nSpec = 1;
  UseMaterial();

  // Bind textures and set tex uniforms.
  int texCount = inTex.size();
  for(int i = 0; i < texCount; i++){
    glActiveTexture(GL_TEXTURE0 + i);
    std::string number{};
    std::string name = inTex[i].type;

    if(name == "diffuse")
      number = std::to_string(nDiff++);
    else if(name == "specular")
      number = std::to_string(nSpec++);

    glBindTexture(GL_TEXTURE_2D, inTex[i].id);
    SetInt(("material." + name + number).c_str(), i);
  }

  // Add auxilliary textures
  for(int i = 0; i < textures.size(); i++){
    int texCount = inTex.size() + i;
    std::string name = textures[i].type;
    glActiveTexture(GL_TEXTURE0 + texCount);
    glBindTexture(GL_TEXTURE_2D, textures[i].id);
    SetInt(("material." + name).c_str(), texCount);
  }
}

// void Material::LoadTextures(aiMaterial* mat, aiTextureType type, std::string name)
// {
//   unsigned int matCount = mat->GetTextureCount(type);
//   for(int i = 0; i < matCount; i++){
//     aiString str;
//     mat->GetTexture(type, i, &str);
//     bool skip = false;

//     // If material already loaded, don't load again.
//     for(int j = 0; j < textures.size(); j++){
//       if(std::strcmp(textures[j].path.data(), str.C_Str()) == 0){
//         skip = true;
//         break;
//       }
//     }

//     if(skip) continue;
    
//     Texture tex{};
//     tex.id = LoadTexFile(str.C_Str());
//     tex.type = name;
//     tex.path = str.C_Str();
//     textures.push_back(tex);
//   }
// }

// unsigned int Material::LoadTexFile(const char* path)
// {
//   std::string fileName = std::string(path);
//   fileName = directory + '/' + fileName;

//   int width, height, channels;
//   unsigned char* data = stbi_load(fileName.c_str(), &width, &height, &channels, 0);
//   if(!data){
//     std::cerr << "ERROR::STBI: Failed to load image data at " << fileName << '\n';
//     return 1;
//   }

//   GLenum format{};
//   if(channels == 4)
//     format = GL_RGBA;
//   else if(channels == 3)
//     format = GL_RGB;
//   else if(channels == 1)
//     format = GL_RED;

//   unsigned int texID{};
//   glGenTextures(1, &texID);
//   glBindTexture(GL_TEXTURE_2D, texID);
//   glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
//   glGenerateMipmap(GL_TEXTURE_2D);
//   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
//   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

//   if(filter == TexFilter::Nearest){
//     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
//     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
//   }
//   else{
//     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//   }
  
//   glBindTexture(GL_TEXTURE_2D, 0);

//   stbi_image_free(data);
//   return texID;
// }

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

void Material::SetTransform(glm::mat4 M, glm::mat4 V, glm::mat4 P, glm::mat3 N)
{
  UseMaterial();
  SetMat4("model", M);
  SetMat4("view", V);
  SetMat4("projection", P);
  SetMat3("norm", N);
}

void Material::AddLight(std::string name, Light* light)
{
  if(!light){
    std::cerr << "Light pointer was null. Light data transfer aborted." << '\n';
    return;
  }

  UseMaterial();
  SetVec3((name + ".ambient").c_str(), light->Ambient());
  SetVec3((name + ".diffuse").c_str(), light->Diffuse());
  SetVec3((name + ".specular").c_str(), light->Specular());

  if(DirectionalLight* dl = dynamic_cast<DirectionalLight*>(light)){
    SetVec3((name + ".direction").c_str(), dl->Direction());
    std::cout << "added dlight" << '\n';
  }
  else if(PointLight* pl = dynamic_cast<PointLight*>(light)){
    SetVec3((name + ".position").c_str(), pl->Position());
    SetFloat((name + ".constant").c_str(), pl->Constant());
    SetFloat((name + ".linear").c_str(), pl->Linear());
    SetFloat((name + ".quadratic").c_str(), pl->Quadratic());
    std::cout << "added plight" << '\n';
  }
  else std::cout << "Light type could not be deduced." << '\n';
}
