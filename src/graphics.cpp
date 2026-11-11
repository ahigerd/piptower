#include "graphics.h"
#include "pipsystem.h"

namespace Pip {

Font::Font(const std::string& name, float fontSize)
: fontSize(fontSize), ctx(PipSystem::instance()->nvgContext()), nvgHandle(-1)
{
  nvgHandle = nvgFindFont(ctx, name.c_str());
  if (nvgHandle < 0) {
    nvgHandle = nvgCreateFont(ctx, name.c_str(), ("res/" + name + ".ttf").c_str());
  }
}

void Font::makeCurrent()
{
  nvgFontFaceId(ctx, nvgHandle);
  nvgFontSize(ctx, fontSize);
  nvgTextLetterSpacing(ctx, spacing);
  nvgTextLineHeight(ctx, lineHeight);
}

void Path::moveTo(float x, float y)
{
  steps.emplace_back(Step(Move, { x, y }));
}

void Path::lineTo(float x, float y)
{
  steps.emplace_back(Step(Line, { x, y }));
}

void Path::bezierTo(float c1x, float c1y, float c2x, float c2y, float x, float y)
{
  steps.emplace_back(Step(Bezier, { c1x, c1y, c2x, c2y, x, y }));
}

void Path::quadTo(float cx, float cy, float x, float y)
{
  steps.emplace_back(Step(Quad, { cx, cy, x, y }));
}

void Path::arcTo(float x1, float y1, float x2, float y2, float radius)
{
  steps.emplace_back(Step(ArcTo, { x1, y1, x2, y2, radius }));
}

void Path::arc(float cx, float cy, float r, float angle0, float angle1, bool clockwise)
{
  steps.emplace_back(Step(Arc, { cx, cy, r, angle0, angle1, clockwise ? 1.0f : 0.0f }));
}

void Path::rect(float x, float y, float w, float h)
{
  steps.emplace_back(Step(Rect, { x, y, w, h }));
}

void Path::roundedRect(float x, float y, float w, float h, float radius)
{
  steps.emplace_back(Step(RoundedRect, { x, y, w, h, radius }));
}

void Path::ellipse(float cx, float cy, float rx, float ry)
{
  steps.emplace_back(Step(Ellipse, { cx, cy, rx, ry }));
}

void Path::circle(float cx, float cy, float r)
{
  steps.emplace_back(Step(Circle, { cx, cy, r }));
}

void Path::apply(const Pip::PointF& origin) const
{
  NVGcontext* ctx = PipSystem::instance()->nvgContext();
  nvgBeginPath(ctx);
  for (const Step& step : steps) {
    switch (step.action) {
    case Move:
      nvgMoveTo(ctx, origin.x + step.args[0], origin.x + step.args[1]);
      break;
    case Line:
      nvgLineTo(ctx, origin.x + step.args[0], origin.x + step.args[1]);
      break;
    case Bezier:
      nvgBezierTo(ctx,
        origin.x + step.args[0], origin.y + step.args[1],
        origin.x + step.args[2], origin.y + step.args[3],
        origin.x + step.args[4], origin.y + step.args[5]
      );
      break;
    case Quad:
      nvgQuadTo(ctx,
        origin.x + step.args[0], origin.y + step.args[1],
        origin.x + step.args[2], origin.y + step.args[3]
      );
      break;
    case ArcTo:
      nvgArcTo(ctx,
        origin.x + step.args[0], origin.y + step.args[1],
        origin.x + step.args[2], origin.y + step.args[3],
        step.args[4]
      );
      break;
    case Arc:
      nvgArc(ctx,
        origin.x + step.args[0], origin.y + step.args[1],
        step.args[2],
        step.args[3], step.args[4],
        step.args[5] != 0.0f
      );
      break;
    case Rect:
      nvgRect(ctx, origin.x + step.args[0], origin.y + step.args[1], step.args[2], step.args[3]);
      break;
    case RoundedRect:
      nvgRoundedRect(ctx, origin.x + step.args[0], origin.y + step.args[1], step.args[2], step.args[3], step.args[4]);
      break;
    case Ellipse:
      nvgEllipse(ctx, origin.x + step.args[0], origin.x + step.args[1], step.args[2], step.args[3]);
      break;
    case Circle:
      nvgCircle(ctx, origin.x + step.args[0], origin.y + step.args[1], step.args[2]);
      break;
    }
  }
}

}
