#ifndef PIP_TEXTUREBUFFER_H
#define PIP_TEXTUREBUFFER_H

#include <cstdint>
#include <memory>
#include <string>

class TextureBuffer
{
public:
  TextureBuffer();
  explicit TextureBuffer(const std::string& path, bool interpolate = true);
  ~TextureBuffer();

  explicit inline operator bool() const { return data.get(); }
  bool load(const std::string& path, bool interpolate = true);

  std::uint32_t handle() const { return textureID; }

  bool bind(std::uint32_t slot);

  int width;
  int height;
  int channels;

private:
  struct Deleter {
    void operator()(unsigned char* data);
  };

  std::unique_ptr<unsigned char, Deleter> data;
  std::uint32_t textureID;
};

#endif
