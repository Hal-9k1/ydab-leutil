#pragma once
#include <gtk/gtk.h>
#include <string>

#include "ModelRepository.hpp"
#include "UILoader.hpp"
#include "SpectrumViewer.hpp"
#include "ProgramEditor.hpp"
#include "Spectrometer.hpp"

class Navpane;

class Workspace
{
public:
  Workspace(const UILoader &ui, ModelRepository &models, Navpane &navpane, Spectrometer &hpp);
  void openSpectrum(const std::string &name);
  void openProgram(const std::string &name);

private:
  ModelRepository &models;
  Navpane &navpane;
  SpectrumViewer viewer;
  ProgramEditor editor;
  GtkStack *stack;
  GtkWidget *viewerContainer;
  GtkWidget *editorContainer;

  int findNavpaneNode(const char *path, const char *name, GtkTreeIter &iter);
};
