#pragma once
#include <gtk/gtk.h>
#include <string>

#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "UILoader.hpp"

class Workspace
{
public:
  Workspace(const UILoader &ui, ModelRepository &models, Navpane &navpane);
  void openSpectrum(const std::string &name);
  void openProgram(const std::string &name);

private:
  ModelRepository &models;
  Navpane &navpane;
  GtkStack *stack;
  GtkWidget *viewer;
  GtkDrawingArea *viewerCanvas;
  GtkWidget *editor;
  GtkDrawingArea *editorCanvas;
};
