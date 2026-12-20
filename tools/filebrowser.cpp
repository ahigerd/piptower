#include "filebrowser.h"
#include "pipsystem.h"

FileBrowser::FileBrowser(const std::string& path, const HUDParent& parent)
: HUDEntity(parent), fileList(path, this)
{
  setAnchor(HUDElement::Fill);
  fileList.setAnchor(HUDElement::Fill);
}

void FileBrowser::setFilter(const std::string& extension)
{
  fileList.setFilter(extension);
}

void FileBrowser::setPath(const std::string& pathStr)
{
  fileList.setPath(pathStr);
}

void FileBrowser::onStart(Scene* scene)
{
  fileList.onFileSelected = onFileSelected;
  HUDEntity::onStart(scene);
}
