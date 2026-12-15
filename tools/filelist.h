#ifndef PIP_FILELIST_H
#define PIP_FILELIST_H

#include "ecs/entity.h"
#include "ecs/hudelement.h"
#include "mousebuttonlistener.h"
#include "scrollbar.h"
#include <filesystem>
#include <functional>
#include <vector>

class FileList : public Entity, public HUDElement, public MouseButtonListener
{
public:
  FileList(const std::string& path = ".", HUDElement* parent = nullptr);

  void onUpdate(float) override;
  void onHUDRender(Scene*);

  void mouseDownEvent(Pip::MouseEvent* event) override;

  void setFilter(const std::string& extension);
  void setPath(const std::string& pathStr);
  std::function<void(const std::filesystem::path&)> onFileSelected;

private:
  ScrollBar scroll;

  std::filesystem::path path;
  std::vector<std::string> files;
  std::vector<float> columns;
  std::string ext;
  std::string selectedFile;
  Pip::Path selectedRect;
  float doubleClickTime;
  float selectDisableTime;
};

#endif
