#include "Renderer.h"

#include <GLFW/glfw3.h>
#include <iostream>

void GLClearError(void)
{
   while (glGetError() != GL_NO_ERROR) {}
}

bool GLLogCall(const char* function, const char* file, int line)
{
   bool clean = true;
   while (GLenum error = glGetError()) {
      std::cout << "[OpenGL Error] (" << error << ")" << function << " " << file << ": " << line << std::endl;
      clean = false;
   }
   return clean;
}

Renderer::Renderer()
{
}

Renderer::~Renderer()
{
}

void Renderer::Clear(float r, float g, float b, float a) const
{
   GL_CALL(glClearColor(r, g, b, a));
   GL_CALL(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));
}

void Renderer::Draw(const VertexArray &va, const IndexBuffer &ib, const Shader &shader)
{
   shader.Bind();
   va.Bind();
   ib.Bind();
   GL_CALL(glDrawElements(GL_TRIANGLES, ib.GetCount(), GL_UNSIGNED_INT, nullptr));
}

void Renderer::Draw(const VertexArray &va, const Shader &shader, int start, int count)
{
   shader.Bind();
   va.Bind();
   GL_CALL(glDrawArrays(GL_TRIANGLES, start, count));
}
