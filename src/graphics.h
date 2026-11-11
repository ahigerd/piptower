#ifndef PIP_GRAPHICS_H
#define PIP_GRAPHICS_H

#include <string>
#include <type_traits>
#include <vector>
#include "nanovg/nanovg.h"

namespace Pip {

template <typename T = int>
struct Point
{
  Point() = default;
  Point(T x, T y) : x(x), y(y) {}
  Point(const Point&) = default;
  Point(Point&&) = default;

  Point& operator=(const Point&) = default;
  Point& operator=(Point&&) = default;

  union
  {
    T point[2];
    struct {
      T x;
      T y;
    };
  };
};

using PointF = Point<float>;

template <typename T = int>
struct Rect
{
  Rect() : x(0), y(0), width(0), height(0) {}
  Rect(T x, T y, T w, T h) : x(x), y(y), width(w), height(h) {}
  Rect(Point<T> topLeft, Point<T> bottomRight)
    : x(topLeft.x), y(topLeft.y), width(bottomRight.x - x), height(bottomRight.y - y) {}
  Rect(const Rect&) = default;
  Rect(Rect&&) = default;

  Rect& operator=(const Rect&) = default;
  Rect& operator=(Rect&&) = default;

  Pip::Point<T> center() const
  {
    return Pip::Point<T>(x + width / 2.0f, y + height / 2.0f);
  }

  bool contains(const Point<T>& pos) const
  {
    if (pos.x < x || pos.y < y)
      return false;
    if constexpr (std::is_integral_v<T>) {
      return pos.x < x + width && pos.y < y + height;
    } else {
      return pos.x <= x + width && pos.y <= y + height;
    }
  }


  union
  {
    T bounds[4];
    struct {
      T x;
      T y;
      T width;
      T height;
    };
  };
};

using RectF = Rect<float>;

class Font
{
public:
  Font(const std::string& name, float fontSize = 10.0f);
  Font(const Font&) = default;
  Font(Font&&) = default;

  Font& operator=(const Font&) = default;
  Font& operator=(Font&&) = default;

  float fontSize = 10.0f;
  float spacing = 0.0f;
  float lineHeight = 1.0f;

  void makeCurrent();

private:
  NVGcontext* ctx;
  int nvgHandle;
};

class Path
{
public:
  Path() = default;
  Path(const Path&) = default;
  Path(Path&&) = default;

  Path& operator=(const Path&) = default;
  Path& operator=(Path&&) = default;

  void moveTo(float x, float y);
  inline void moveTo(const Pip::PointF& pos) { moveTo(pos.x, pos.y); }

  void lineTo(float x, float y);
  inline void lineTo(const Pip::PointF& pos) { lineTo(pos.x, pos.y); }

  void bezierTo(float c1x, float c1y, float c2x, float c2y, float x, float y);
  inline void bezierTo(const Pip::PointF& c1, const Pip::PointF& c2, const Pip::PointF& pos) { bezierTo(c1.x, c1.y, c2.x, c2.y, pos.x, pos.y); }

  void quadTo(float cx, float cy, float x, float y);
  inline void quadTo(const Pip::PointF& c, const Pip::PointF& pos) { quadTo(c.x, c.y, pos.x, pos.y); }

  void arcTo(float x1, float y1, float x2, float y2, float radius);
  inline void arcTo(const Pip::PointF& p1, const Pip::PointF& p2, float radius) { arcTo(p1.x, p1.y, p2.x, p2.y, radius); }

  void arc(float cx, float cy, float r, float angle0, float angle1, bool clockwise);
  inline void arc(const Pip::PointF& center, float radius, float a0, float a1, bool clockwise) { arc(center.x, center.y, radius, a0, a1, clockwise); }

  void rect(float x, float y, float w, float h);
  inline void rect(const Pip::RectF& r) { rect(r.x, r.y, r.width, r.height); }
  inline void rect(const Pip::PointF& topLeft, const Pip::PointF& bottomRight) { rect(Pip::RectF(topLeft, bottomRight)); }

  void roundedRect(float x, float y, float w, float h, float radius);
  inline void roundedRect(const Pip::RectF& r, float radius) { roundedRect(r.x, r.y, r.width, r.height, radius); }
  inline void roundedRect(const Pip::PointF& topLeft, const Pip::PointF& bottomRight, float radius) { roundedRect(Pip::RectF(topLeft, bottomRight), radius); }

  // Creates new rounded rectangle shaped sub-path with varying radii for each corner.
  //void nvgRoundedRectVarying(NVGcontext* ctx, float x, float y, float w, float h, float radTopLeft, float radTopRight, float radBottomRight, float radBottomLeft);

  void ellipse(float cx, float cy, float rx, float ry);
  inline void ellipse(const Pip::PointF& center, float rx, float ry) { ellipse(center.x, center.y, rx, ry); }
  inline void ellipse(const Pip::RectF& rect) { ellipse(rect.center(), rect.width / 2.0f, rect.height / 2.0f); }

  void circle(float cx, float cy, float r);
  inline void circle(const Pip::PointF& center, float r) { circle(center.x, center.y, r); }

  void apply(const Pip::PointF& origin) const;

private:
  enum Action {
    Move,
    Line,
    Bezier,
    Quad,
    ArcTo,
    Arc,
    Rect,
    RoundedRect,
    Ellipse,
    Circle,
  };
  struct Step {
    Step(Action action, const std::vector<float>& args) : action(action), args(args) {}

    Action action;
    std::vector<float> args;
  };
  std::vector<Step> steps;
};

class HUDImage
{
public:
  explicit HUDImage(const std::string& path);
};

}

#endif
