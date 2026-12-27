#pragma once

#include "IndexBuffer.h"
#include "Shader.h"
#include "VertexArray.h"

#include <cassert>

#define GL_ASSERT(x) assert((x))
#define GL_CALL(x) \
   GLClearError(); \
   x; \
   GL_ASSERT(GLLogCall(#x, __FILE__, __LINE__));

void GLClearError(void);
bool GLLogCall(const char* function, const char* file, int line);

class Renderer
{
public:
   Renderer();
   virtual ~Renderer();

   void Clear(float r, float g, float b, float a) const;
   void Draw(const VertexArray& va, const IndexBuffer& ib, const Shader& shader);
   void Draw(const VertexArray& va, const Shader& shader, int start, int count);

private:
};
