#pragma once

#include <cassert>
#include <GLFW/glfw3.h>
#include <vector>

struct VertexBufferElement
{
   unsigned int count;
   unsigned int type;
   bool normalized;

   static unsigned int GetSizeOfType(unsigned int type)
   {
      switch (type)
      {
         case GL_FLOAT: return 4;
         case GL_UNSIGNED_INT: return 4;
         case GL_UNSIGNED_BYTE: return 1;
      }
      assert(false);
      return 0;
   }
};

class VertexBufferLayout
{
public:
   VertexBufferLayout() :
      m_Stride(0)
   {
   }

   ~VertexBufferLayout() = default;

   template<typename T>
   void Push(unsigned int count)
   {
      static_assert(false, "Unused overload");
   }

   template<>
   void Push<float>(unsigned int count)
   {
      m_Elements.push_back({ count, GL_FLOAT, false });
      m_Stride += count * sizeof(float);
   }

   template<>
   void Push<unsigned int>(unsigned int count)
   {
      m_Elements.push_back({ count, GL_UNSIGNED_INT, false });
      m_Stride += count * sizeof(unsigned int);
   }

   template<>
   void Push<unsigned char>(unsigned int count)
   {
      m_Elements.push_back({ count, GL_UNSIGNED_BYTE, true });
      m_Stride += count * sizeof(unsigned char);
   }

   const std::vector<VertexBufferElement>& GetElements() const { return m_Elements; }
   unsigned int GetStride() const { return m_Stride; }

private:
   std::vector<VertexBufferElement> m_Elements;
   unsigned int m_Stride;
};