#pragma once

#include <glm/gtc/matrix_transform.hpp>
#include <string>
#include <unordered_map>

class Shader
{
public:
   Shader(const std::string &filename);
   virtual ~Shader();

   void Bind() const;
   void Unbind() const;

   void SetUniform4f(const std::string& name, float v1, float v2, float v3, float v4);
   void SetUniform3f(const std::string& name, float v1, float v2, float v3);
   void SetUniform1f(const std::string& name, float f);
   void SetUniform1i(const std::string& name, int i);
   void SetUniformMatrix4fv(const std::string& name, const glm::mat4& trans);

private:
   struct ShaderProgramSource
   {
      std::string VertexSource;
      std::string FragmentSource;
   };

   unsigned int GetUniformLocation(const std::string& name);
   unsigned int CreateShader(const std::string& vertexShader, const std::string& fragmentShader);
   unsigned int CompileShader(unsigned int type, const std::string& source);
   ShaderProgramSource ParseShaders(const std::string& filename);

   unsigned int m_RendererId;
   std::string m_FilePath;
   std::unordered_map<std::string, unsigned int> m_uniformLocationCache;

};
