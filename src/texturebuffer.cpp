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
: textureID(0), width(0), height(0), channels(0), interpolate(false), dirty(false)
{
  // initializers only
}

TextureBuffer::TextureBuffer(const std::string& path, bool interpolate)
: textureID(0), width(0), height(0), channels(0), data(nullptr), interpolate(interpolate), dirty(false)
{
  load(path, interpolate);
}

TextureBuffer::TextureBuffer(int width, int height, int channels, bool interpolate)
: textureID(0), width(width), height(height), channels(channels), interpolate(interpolate), dirty(false)
{
  pixelData.resize(width * height * channels);
  data = pixelData.data();
}

TextureBuffer::~TextureBuffer()
{
  if (textureID)
    glDeleteTextures(1, &textureID);
}

bool TextureBuffer::makeTexture()
{
  if (channels == 1)
    glFormat = GL_RED;
  else if (channels == 2)
    return 0; // WebGL2 doesn't support RG
  else if (channels == 3)
    glFormat = GL_RGB;
  else if (channels == 4)
    glFormat = GL_RGBA;
  glGenTextures(1, &textureID);
  glBindTexture(GL_TEXTURE_2D, textureID);
  glTexImage2D(GL_TEXTURE_2D, 0, glFormat, width, height, 0, glFormat, GL_UNSIGNED_BYTE, data);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, interpolate ? GL_LINEAR : GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, interpolate ? GL_LINEAR : GL_NEAREST);
  return !PipSystem::glError();
}

bool TextureBuffer::load(const std::string& path, bool interpolate)
{
  stbiData.reset(stbi_load(path.c_str(), &width, &height, &channels, 4));
  if (!stbiData) {
    std::cerr << "[ERR] Failed to load image " << path << std::endl;
    return false;
  }

  pixelData.clear();
  data = stbiData.get();
  channels = 4;
  return true;
}

bool TextureBuffer::bind(std::uint32_t slot)
{
  if (!textureID) {
    makeTexture();
  }
  glActiveTexture(slot);
  glBindTexture(GL_TEXTURE_2D, textureID);
  if (dirty) {
    glTexImage2D(GL_TEXTURE_2D, 0, glFormat, width, height, 0, glFormat, GL_UNSIGNED_BYTE, data);
    dirty = false;
  }
  return !PipSystem::glError();
}

std::uint32_t TextureBuffer::pixel(int x, int y) const
{
  if (x < 0 || y < 0 || x >= width || y >= height)
    return 0;
  int i = (y * width + x) * channels;
  std::uint32_t color = 0;
  for (int c = 0; c < channels; c++) {
    color = (color << 8) | data[i + c];
  }
  if (channels == 3) {
    color = (color << 8) | 0xFF;
  }
  return color;
}

void TextureBuffer::setPixel(int x, int y, std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a)
{
  dirty = true;
  int i = (y * width + x) * channels;
  if (channels == 1) {
    data[i] = a;
  } else if (channels >= 3) {
    data[i] = r;
    data[i + 1] = g;
    data[i + 2] = b;
    if (channels == 4) {
      data[i + 3] = a;
    }
  }
}
