#include "Texture.h"

#include "Renderer.h"
#include "stb_image.h"

#include <iostream>

Texture::Texture(const std::string& path, unsigned int format) :
   data(nullptr),
   textureUnit(GL_TEXTURE0 + count++)
{
   GL_CALL(glGenTextures(1, &handle));
   GL_CALL(glBindTexture(GL_TEXTURE_2D, handle));
   GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT));
   GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT));
   GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
   GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));

   int width, height, channels;
   stbi_set_flip_vertically_on_load(true);
   data = stbi_load(path.c_str(), &width, &height, &channels, 0);
   if (data != nullptr) {
      GL_CALL(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, format, GL_UNSIGNED_BYTE, data));
      GL_CALL(glGenerateMipmap(GL_TEXTURE_2D));
   } else {
      std::cout << "Failed to load texture" << std::endl;
   }
}

Texture::~Texture()
{
   stbi_image_free(data);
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
