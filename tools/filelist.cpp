#include "filelist.h"
#include "event.h"
#include "graphics.h"
#include "pipsystem.h"
#include <algorithm>

FileList::FileList(const std::string& path, HUDElement* parent)
: HUDEntity(parent), scroll(this), doubleClickTime(0), selectDisableTime(0)
{
  setPath(path);
  scroll.setAnchor(HUDElement::South | HUDElement::HFill);
}

void FileList::setFilter(const std::string& extension)
{
  ext = extension;
  setPath(path);
}

void FileList::setPath(const std::string& pathStr)
{
  doubleClickTime = 0;
  selectDisableTime = 1.f/60.f;
  selectedRect = {};
  selectedFile.clear();
  scroll.setValue(0);

  path = std::filesystem::absolute(pathStr).lexically_normal();
  if (path.filename() == ".")
    path = path.parent_path();

  files.clear();
  if (path != path.parent_path())
    files.push_back("../");
  auto options = std::filesystem::directory_options::skip_permission_denied;
  for (auto entry : std::filesystem::directory_iterator(path, options)) {
    std::string fn = entry.path().filename();
    if (entry.is_symlink()) {
      try {
        entry = std::filesystem::directory_entry(std::filesystem::canonical(entry.path()));
      } catch (std::filesystem::filesystem_error&) {
        continue;
      }
    }
    if (entry.is_directory())
      fn += "/";
    else if (!entry.is_regular_file())
      continue;
    else if (!ext.empty() && entry.path().extension() != ext)
      continue;
    files.push_back(fn);
  }
  std::sort(files.begin(), files.end(), [](const std::string& lhs, const std::string& rhs){
    bool lDir = lhs.ends_with('/');
    bool rDir = rhs.ends_with('/');
    if (lDir && !rDir)
      return true;
    if (!lDir && rDir)
      return false;
    return lhs < rhs;
  });
}

void FileList::onUpdate(float deltaTime)
{
  HUDEntity::onUpdate(deltaTime);
  if (doubleClickTime > 0)
    doubleClickTime -= deltaTime;
  if (selectDisableTime > 0)
    selectDisableTime -= deltaTime;
}

void FileList::onHUDRender(Scene*)
{
  auto [ox, oy] = windowOffset();
  ox -= scroll.value();
  float x = 0;
  float y = 18;
  float w = bounds().width;
  float h = scroll.bounds().y - 4;

  save();
  setFillStyle(nvgRGB(255, 255, 255));
  selectedRect.apply({ ox, oy });
  fill();
  restore();

  Pip::Font f("NotoSans-Regular", 16);
  f.makeCurrent();

  float colWidth = 0;
  columns.clear();
  columns.push_back(0);
  for (const std::string& fn : files) {
    float lineWidth = f.textBounds(fn).width;
    if (lineWidth > colWidth) {
      colWidth = lineWidth;
    }
    if (fn == selectedFile) {
      save();
      setFillStyle(nvgRGB(0, 0, 0));
      drawText(fn, Pip::PointF(ox + x, oy + y));
      restore();
    } else {
      drawText(fn, Pip::PointF(ox + x, oy + y));
    }
    y += 18;
    if (y > h) {
      x += colWidth + 4;
      columns.push_back(x);
      colWidth = 0;
      y = 18;
    }
  }
  float sw = x + colWidth + 4 - bounds().width;
  if (sw < 0)
    sw = 0;
  scroll.setRange(0, sw);
}

void FileList::mouseDownEvent(Pip::MouseEvent* event)
{
  if (selectDisableTime > 0)
    return;

  auto [ox, oy] = windowOffset();
  ox -= scroll.value();
  auto [x, y] = event->pos;
  x -= ox;
  y -= oy;
  float left = 0;
  float right = 0;
  int c = 0;
  for (float cx : columns) {
    if (cx > x) {
      right = cx;
      break;
    }
    left = cx;
    ++c;
  }
  if (right == 0)
    right = bounds().width;
  int row = y / 18;
  float top = row * 18 + 4;
  Pip::Path rectPath;
  rectPath.rect(Pip::RectF(left, top, right - left, 18));
  selectedRect = rectPath;

  int i = row + int((bounds().height - 28) / 18) * (c - 1);
  if (i < files.size()) {
    if (files[i] == selectedFile && doubleClickTime > 0) {
      if (selectedFile.ends_with('/')) {
        setPath(path / selectedFile);
        return;
      } else if (onFileSelected) {
        onFileSelected(path / selectedFile);
      }
    }
    selectedFile = files[i];
    doubleClickTime = 500;
  } else {
    selectedFile.clear();
    selectedRect = {};
  }
}
