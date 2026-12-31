#pragma once

#include <memory>
#include <string>

class Texture
{
public:
   Texture(const std::string& path);
   Texture(const std::string& path, const std::string& typeName);
   Texture(const Texture& other) = default;
   Texture& operator=(const Texture& other) = default;
   virtual ~Texture();

   void Bind();
   void Unbind();

   std::string& GetType() { return typeName; }

private:
   static inline unsigned int count = 0;

   unsigned int handle;
   unsigned char* data;
   unsigned int textureUnit;
   std::string typeName;

   void Initialize(const std::string& path);
};