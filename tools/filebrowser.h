#ifndef PIP_FILEBROWSER_H
#define PIP_FILEBROWSER_H

#include "ecs/entity.h"
#include "ecs/hudelement.h"
#include "filelist.h"
#include <filesystem>

class FileBrowser : public Entity, public HUDElement
{
public:
  FileBrowser(const std::string& path = ".", HUDElement* parent = nullptr);

  void onUpdate(float) override;

  void setFilter(const std::string& extension);
  void setPath(const std::string& pathStr);

  std::function<void(const std::filesystem::path&)> onFileSelected;

private:
  FileList fileList;
  std::filesystem::path path;
};

#endif
