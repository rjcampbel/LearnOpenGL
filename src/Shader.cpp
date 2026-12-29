#include "Shader.h"

#include "Renderer.h"

#include <fstream>
#include <GLFW/glfw3.h>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <sstream>

Shader::ShaderProgramSource Shader::ParseShaders(const std::string& filename)
{
   enum class ShaderType{
      NONE = -1,
      VERTEX = 0,
      FRAGMET = 1,
   };

   std::ifstream stream(filename);
   std::string line;
   std::stringstream ss[2];
   ShaderType type = ShaderType::NONE;
   while (getline(stream, line)) {
      if (line.find("#shader") != std::string::npos) {
         if (line.find("vertex") != std::string::npos) {
            type = ShaderType::VERTEX;
         } else if (line.find("fragment") != std::string::npos) {
            type = ShaderType::FRAGMET;
         }
      } else {
         ss[(size_t)type] << line << std::endl;
      }
   }

   return ShaderProgramSource{ ss[0].str(), ss[1].str()};
}

unsigned int Shader::CompileShader(unsigned int type, const std::string& source)
{
   unsigned int id;
   GL_CALL(id = glCreateShader(type));
   const char* src = source.c_str();
   GL_CALL(glShaderSource(id, 1, &src, nullptr));
   GL_CALL(glCompileShader(id));

   int result;
   GL_CALL(glGetShaderiv(id, GL_COMPILE_STATUS, &result));
   if (result == GL_FALSE)
   {
      int length;
      GL_CALL(glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length));
      char* message = (char*)alloca(length * sizeof(char));
      GL_CALL(glGetShaderInfoLog(id, length, &length, message));
      std::cout << "Failed to compiler shader:" << std::endl << message << std::endl;
      GL_CALL(glDeleteShader(id));
      return 0;
   }
   return id;
}

unsigned int Shader::CreateShader(const std::string& vertexShader, const std::string& fragmentShader)
{
   unsigned int program;
   GL_CALL(program = glCreateProgram());
   unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexShader);
   unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentShader);
   GL_CALL(glAttachShader(program, vs));
   GL_CALL(glAttachShader(program, fs));

   GL_CALL(glLinkProgram(program));

   GLint result;
   GL_CALL(glGetProgramiv(program, GL_LINK_STATUS, &result));
   if (result == GL_FALSE)
   {
      GLint length;
      GL_CALL(glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length));
      char* message = (char*)alloca(length * sizeof(char));
      GL_CALL(glGetProgramInfoLog(program, length, &length, message));
      std::cout << "Failed to validate program:" << std::endl << message << std::endl;
      GL_CALL(glDeleteShader(vs));
      GL_CALL(glDeleteShader(fs));
      return 0;
   }

   // GL_CALL(glValidateProgram(program));

   // GL_CALL(glGetProgramiv(program, GL_VALIDATE_STATUS, &result));
   // if (result == GL_FALSE)
   // {
   //    GLint length;
   //    GL_CALL(glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length));
   //    char* message = (char*)alloca(length * sizeof(char));
   //    GL_CALL(glGetProgramInfoLog(program, length, &length, message));
   //    std::cout << "Failed to validate program:" << std::endl << message << std::endl;
   //    GL_CALL(glDeleteShader(vs));
   //    GL_CALL(glDeleteShader(fs));
   //    return 0;
   // }

   GL_CALL(glDeleteShader(vs));
   GL_CALL(glDeleteShader(fs));
   return program;
}

Shader::Shader(const std::string& filename) :
   m_FilePath(filename)
{
   ShaderProgramSource source = ParseShaders(filename);
   m_RendererId = CreateShader(source.VertexSource, source.FragmentSource);
}

Shader::~Shader()
{
   GL_CALL(glDeleteProgram(m_RendererId));
}

void Shader::Bind() const
{
   GL_CALL(glUseProgram(m_RendererId));
   GL_CALL(glUniform1i(glGetUniformLocation(m_RendererId, "texture1"), 0));
   GL_CALL(glUniform1i(glGetUniformLocation(m_RendererId, "texture2"), 1));
}

void Shader::Unbind() const
{
   GL_CALL(glUseProgram(0));
}

void Shader::SetUniform4f(const std::string &name, float v1, float v2, float v3, float v4)
{
   GL_CALL(glUniform4f(GetUniformLocation(name), v1, v2, v3, v4));
}

void Shader::SetUniform3f(const std::string &name, float v1, float v2, float v3)
{
   GL_CALL(glUniform3f(GetUniformLocation(name), v1, v2, v3));
}

void Shader::SetUniform1f(const std::string &name, float f)
{
   GL_CALL(glUniform1f(GetUniformLocation(name), f));
}

void Shader::SetUniform1i(const std::string &name, int i)
{
   GL_CALL(glUniform1i(GetUniformLocation(name), i));
}

void Shader::SetUniformMatrix4fv(const std::string &name, const glm::mat4 &trans)
{
   GL_CALL(glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, glm::value_ptr(trans)));
}

unsigned int Shader::GetUniformLocation(const std::string &name)
{
   if (m_uniformLocationCache.find(name) != m_uniformLocationCache.end()) {
      return m_uniformLocationCache[name];
   }

   GL_CALL(int location = glGetUniformLocation(m_RendererId, name.c_str()));
   if (location == -1) {
      std::cout << "Warning: uniform '" << name << "' doesn't exist!" << std::endl;
   }

   m_uniformLocationCache[name] = location;
   return location;
}
