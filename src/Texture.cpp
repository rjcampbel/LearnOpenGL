#include "Texture.h"

#include "Renderer.h"
#include "stb_image.h"

#include <iostream>
#include <memory>

Texture::Texture(const std::string& path) :
   data(nullptr),
   textureUnit(GL_TEXTURE0 + count++)
{
   Initialize(path);
}

Texture::Texture(const std::string &path, const std::string& typeName) :
   data(nullptr),
   textureUnit(GL_TEXTURE0 + count++),
   typeName(typeName)
{
   Initialize(path);
}

Texture::~Texture()
{
   // stbi_image_free(data);
}

void Texture::Bind()
{
   glActiveTexture(textureUnit);
   glBindTexture(GL_TEXTURE_2D, handle);
}

void Texture::Unbind()
{
   glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::Initialize(const std::string& path)
{
   GL_CALL(glGenTextures(1, &handle));

   int width, height, channels;
   stbi_set_flip_vertically_on_load(true);
   data = stbi_load(path.c_str(), &width, &height, &channels, 0);
   if (data != nullptr) {
      GLenum format;
      if (channels == 1) {
         format = GL_RED;
      } else if (channels == 3) {
         format = GL_RGB;
      } else if (channels == 4) {
         format = GL_RGBA;
      }

      GL_CALL(glBindTexture(GL_TEXTURE_2D, handle));
      GL_CALL(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, format, GL_UNSIGNED_BYTE, data));
      GL_CALL(glGenerateMipmap(GL_TEXTURE_2D));

      GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT));
      GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT));
      GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR));
      GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
   } else {
      std::cout << "Failed to load texture" << std::endl;
   }
}
