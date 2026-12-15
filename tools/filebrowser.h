#ifndef PIP_FILEBROWSER_H
#define PIP_FILEBROWSER_H

#include "ecs/entity.h"
#include "ecs/hudelement.h"
#include "filelist.h"
#include "scrollbar.h"
#include <filesystem>

class FileBrowser : public Entity, public HUDElement
{
public:
  FileBrowser(const std::string& path = ".", HUDElement* parent = nullptr);

  void onUpdate(float) override;

  void setFilter(const std::string& extension);
  void setPath(const std::string& pathStr);

private:
  FileList fileList;
  ScrollBar scroll;
  std::filesystem::path path;
};

#endif
