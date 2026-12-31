#include "Model.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <filesystem>
#include <iostream>
#include <memory>

Model::Model(Renderer& renderer, const std::string &path) :
   renderer(renderer)
{
   loadModel(path);
}

void Model::Draw(Shader &shader)
{
   for (auto& mesh: meshes) {
      mesh->Draw(shader);
   }
}

void Model::loadModel(const std::string &path)
{
   Assimp::Importer importer;
   const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs);

   if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
      std::cout << "ERROR::ASSIMP::" << importer.GetErrorString() << std::endl;
      return;
   }

   directory = std::filesystem::path(path).parent_path();
   processNode(scene->mRootNode, scene);
}

void Model::processNode(aiNode *node, const aiScene *scene)
{
   for (size_t i = 0; i < node->mNumMeshes; i++) {
      aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
      meshes.push_back(processMesh(mesh, scene));
   }

   for (size_t i = 0; i < node->mNumChildren; i++) {
      processNode(node->mChildren[i], scene);
   }
}

std::unique_ptr<Mesh> Model::processMesh(aiMesh *mesh, const aiScene *scene)
{
   std::vector<Mesh::Vertex> vertices;
   std::vector<unsigned int> indices;

   for (size_t i = 0; i < mesh->mNumVertices; i++) {
      Mesh::Vertex vertex;
      glm::vec3 vector;
      vector.x = mesh->mVertices[i].x;
      vector.y = mesh->mVertices[i].y;
      vector.z = mesh->mVertices[i].z;
      vertex.Position = vector;

      vector.x = mesh->mNormals[i].x;
      vector.y = mesh->mNormals[i].y;
      vector.z = mesh->mNormals[i].z;
      vertex.Normal = vector;

      if (mesh->mTextureCoords[0]) {
         glm::vec2 vec;
         vec.x = mesh->mTextureCoords[0][i].x;
         vec.y = mesh->mTextureCoords[0][i].y;
         vertex.TexCoords = vec;
      } else {
         vertex.TexCoords = glm::vec2(0.0f);
      }
      vertices.push_back(vertex);
   }

   for (size_t i = 0; i < mesh->mNumFaces; i++) {
      aiFace face = mesh->mFaces[i];
      for (size_t j = 0; j < face.mNumIndices; j++) {
         indices.push_back(face.mIndices[j]);
      }
   }

   std::vector<std::shared_ptr<Texture>> textures;
   if (mesh->mMaterialIndex >= 0) {
      aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
      auto diffuseMaps = loadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_diffuse");
      textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());
      auto specularMaps = loadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular");
      textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());
   }
   return std::make_unique<Mesh>(renderer, vertices, indices, std::move(textures));
}

std::vector<std::shared_ptr<Texture>> Model::loadMaterialTextures(aiMaterial *mat, aiTextureType type, const std::string &typeName)
{
   std::vector<std::shared_ptr<Texture>> textures;
   for (size_t i = 0; i < mat->GetTextureCount(type); i++) {
      aiString str;
      mat->GetTexture(type, i, &str);
      if (textureMap.find(str.C_Str()) != textureMap.end()) {
         textures.push_back(textureMap.at(str.C_Str()));
      } else {
         std::string path = directory + "/" + str.C_Str();
         auto texture = std::make_shared<Texture>(path, typeName);
         textures.push_back(texture);
         textureMap.insert({str.C_Str(), texture});
      }
   }
   return textures;
}
