#pragma once
#include <gtk/gtk.h>
#include <memory>

class Lifecycle
{
public:
  Lifecycle(GtkApplication *app);
  void init();

private:
  GtkApplication *app;
  ModelRepository models;
  std::unique_ptr<Workspace> workspace;
  std::unique_ptr<Navpane> navpane;
};
