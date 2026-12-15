#include "pipsystem.h"
#include "scene.h"
#include "filebrowser.h"

int main() {
  PipSystem sys("Rig Tool");

  Scene scene;
  FileBrowser b;
  b.setFilter(".rig");
  scene.add(&b);
  sys.addScene(&scene);

  return sys.exec();
}
