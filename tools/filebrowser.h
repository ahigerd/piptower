#ifndef PIP_FILEBROWSER_H
#define PIP_FILEBROWSER_H

#include "ecs/hudentity.h"
#include "filelist.h"
#include <filesystem>

class FileBrowser : public HUDEntity
{
public:
  FileBrowser(const std::string& path = ".", const HUDParent& parent = nullptr);

  void onStart(Scene*) override;

  void setFilter(const std::string& extension);
  void setPath(const std::string& pathStr);

  std::function<void(const std::filesystem::path&)> onFileSelected;

private:
  FileList fileList;
  std::filesystem::path path;
};

#endif
