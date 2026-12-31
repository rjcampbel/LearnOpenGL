#pragma once

#include "IndexBuffer.h"
#include "Renderer.h"
#include "Shader.h"
#include "Texture.h"
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "VertexBufferLayout.h"

#include <vector>
#include <memory>

class Mesh
{
public:
   struct Vertex {
      glm::vec3 Position;
      glm::vec3 Normal;
      glm::vec2 TexCoords;
   };

   Mesh(Renderer& renderer, std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<std::shared_ptr<Texture>> textures);
   Mesh(Mesh&& other) = default;
   virtual ~Mesh() = default;

   void Draw(Shader& shader);

private:
   std::vector<Vertex> vertices;
   std::vector<unsigned int> indices;
   std::vector<std::shared_ptr<Texture>> textures;

   Renderer& renderer;
   VertexArray va;
   VertexBuffer vb;
   IndexBuffer ib;
   VertexBufferLayout layout;

   void SetupMesh();
};