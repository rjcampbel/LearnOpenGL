#include "Mesh.h"

Mesh::Mesh(Renderer& renderer, std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<std::shared_ptr<Texture>> textures) :
   renderer(renderer),
   vertices(vertices),
   indices(indices),
   textures(std::move(textures)),
   vb(&vertices[0], vertices.size() * sizeof(Vertex)),
   ib(&indices[0], indices.size())
{
   SetupMesh();
}

void Mesh::Draw(Shader &shader)
{
   unsigned int diffuseNr = 1;
   unsigned int specularNr = 1;
   unsigned int normalNr = 1;

   shader.Bind();
   for (size_t i = 0; i < textures.size(); i++) {
      textures[i]->Bind();
      std::string number;
      std::string name = textures[i]->GetType();
      if (name == "texture_diffuse") {
         number = std::to_string(diffuseNr++);
      } else if (name == "texture_specular") {
         number = std::to_string(specularNr++);
      } else if (name == "texture_normal") {
         number = std::to_string(normalNr++);
      }

      name = name + number.c_str();
      if (!name.empty()) {
         shader.SetUniform1i(name, i);
      }
   }

   renderer.Draw(va, ib, shader);
}

void Mesh::SetupMesh()
{
   layout.Push<float>(3);
   layout.Push<float>(3);
   layout.Push<float>(2);
   va.AddBuffer(vb, layout);
}
