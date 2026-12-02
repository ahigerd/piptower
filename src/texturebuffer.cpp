#include "texturebuffer.h"
#include "pipsystem.h"
#include "nanovg/stb_image.h"
#include <iostream>
#include <GLES3/gl3.h>

void TextureBuffer::Deleter::operator()(unsigned char* data)
{
  stbi_image_free(data);
}

TextureBuffer::TextureBuffer()
: textureID(0), width(0), height(0), channels(0)
{
  // initializers only
}

TextureBuffer::TextureBuffer(const std::string& path, bool interpolate)
: textureID(0), width(0), height(0), channels(0)
{
  load(path, interpolate);
}

TextureBuffer::~TextureBuffer()
{
  if (textureID)
    glDeleteTextures(1, &textureID);
}

bool TextureBuffer::load(const std::string& path, bool interpolate)
{
  data.reset(stbi_load(path.c_str(), &width, &height, &channels, 4));
  if (!data) {
    std::cerr << "[ERR] Failed to load image " << path << std::endl;
    return false;
  }

  glGenTextures(1, &textureID);
  glBindTexture(GL_TEXTURE_2D, textureID);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data.get());
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, interpolate ? GL_LINEAR : GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, interpolate ? GL_LINEAR : GL_NEAREST);

  return !PipSystem::glError();
}

bool TextureBuffer::bind(std::uint32_t slot)
{
  glActiveTexture(slot);
  glBindTexture(GL_TEXTURE_2D, textureID);
  return !PipSystem::glError();
}
