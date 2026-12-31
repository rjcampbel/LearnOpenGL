#pragma once

#include "Mesh.h"
#include "Renderer.h"
#include "Shader.h"
#include "Texture.h"

#include <glm/glm.hpp>
#include <assimp/scene.h>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

class Model
{
public:
   Model(Renderer& renderer, const std::string& path);
   virtual ~Model() = default;

   void Draw(Shader& shader);

private:
   Renderer& renderer;
   std::vector<std::unique_ptr<Mesh>> meshes;
   std::string directory;
   std::map<std::string, std::shared_ptr<Texture>> textureMap;

   void loadModel(const std::string& path);
   void processNode(aiNode* node, const aiScene* scene);
   std::unique_ptr<Mesh> processMesh(aiMesh* mesh, const aiScene* scene);
   std::vector<std::shared_ptr<Texture>> loadMaterialTextures(aiMaterial* mat, aiTextureType type, const std::string& typeName);
};