#pragma once
#include <gtk/gtk.h>
#include <memory>
#include "ModelRepository.hpp"
#include "Workspace.hpp"
#include "Navpane.hpp"

class Lifecycle
{
public:
  Lifecycle(GtkApplication *app);
  void init();

private:
  GtkApplication *app;
  ModelRepository models;
  std::unique_ptr<Workspace> pWorkspace;
  std::unique_ptr<Navpane> pNavpane;
};
