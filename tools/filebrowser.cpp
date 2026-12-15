#include "filebrowser.h"
#include "pipsystem.h"
#include "scene.h"

FileBrowser::FileBrowser(const std::string& path, HUDElement* parent)
: HUDElement(this, {}, parent), fileList(path, this), scroll(this)
{
  // initializers only
}

void FileBrowser::setFilter(const std::string& extension)
{
  fileList.setFilter(extension);
}

void FileBrowser::setPath(const std::string& pathStr)
{
  fileList.setPath(pathStr);
}

void FileBrowser::onUpdate(float)
{
  float w = PIP->width();
  float h = PIP->height();
  bounds = Pip::RectF(0, 0, w, h);
  fileList.bounds = Pip::RectF(0, h / 4, w, h / 2);
  scroll.bounds = { 0, h - 24, w, 24 };
}
