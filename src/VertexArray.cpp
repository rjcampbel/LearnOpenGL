#include "VertexArray.h"

#include "Renderer.h"

VertexArray::VertexArray()
{
   GL_CALL(glGenVertexArrays(1, &m_Renderer));
}

VertexArray::~VertexArray()
{
   GL_CALL(glDeleteVertexArrays(1, &m_Renderer));
}

void VertexArray::AddBuffer(const VertexBuffer &vb, const VertexBufferLayout layout)
{
   Bind();
   vb.Bind();
   const auto& elements = layout.GetElements();
   unsigned int offset = 0;
   for (unsigned int i = 0; i < elements.size(); i++) {
      const auto& element = elements[i];
      GL_CALL(glVertexAttribPointer(i, element.count, element.type, element.normalized, layout.GetStride(), (const void*)offset));
      GL_CALL(glEnableVertexAttribArray(i));
      offset += element.count * element.GetSizeOfType(element.type);
   }
}

void VertexArray::Bind() const
{
   glBindVertexArray(m_Renderer);
}

void VertexArray::Unbind() const
{
   glBindVertexArray(0);
}
