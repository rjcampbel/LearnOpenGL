#pragma once

#include <string>

class Texture
{
public:
   Texture(const std::string& path, unsigned int format);
   virtual ~Texture();

   void Bind();
   void Unbind();

private:
   static inline unsigned int count = 0;

   unsigned int handle;
   unsigned char* data;
   unsigned int textureUnit;
};