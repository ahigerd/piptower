#ifndef PIP_TEXTUREBUFFER_H
#define PIP_TEXTUREBUFFER_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

class TextureBuffer
{
public:
  TextureBuffer();
  explicit TextureBuffer(const std::string& path, bool interpolate = true);
  TextureBuffer(int width, int height, int channels = 4, bool interpolate = true);
  TextureBuffer(TextureBuffer&&) = default;
  ~TextureBuffer();

  TextureBuffer& operator=(TextureBuffer&&) = default;

  explicit inline operator bool() const { return data; }
  bool load(const std::string& path, bool interpolate = true);

  std::uint32_t handle() const { return textureID; }

  bool bind(std::uint32_t slot);

  std::uint32_t pixel(int x, int y) const;
  inline void setPixel(int x, int y, std::uint32_t c) { setPixel(x, y, c >> 24, c >> 16, c >> 8, c); }
  void setPixel(int x, int y, std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a = 255);

  int width;
  int height;
  int channels;

private:
  struct Deleter {
    void operator()(unsigned char* data);
  };

  bool makeTexture();

  std::unique_ptr<unsigned char, Deleter> stbiData;
  std::vector<unsigned char> pixelData;
  unsigned char* data;
  std::uint32_t textureID;
  std::uint32_t glFormat;
  bool interpolate;
  bool dirty;
};

#endif
