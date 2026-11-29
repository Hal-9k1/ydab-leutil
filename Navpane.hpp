#pragma once
#include <gtk/gtk.h>
#include <string>
#include <unordered_map>
#include "ModelRepository.hpp"
#include "UILoader.hpp"
#include "Spectrum.hpp"

class Workspace;

class Navpane
{
public:
  Navpane(const UILoader &ui, ModelRepository &models);
  ~Navpane();
  void selectProgram(const std::string &name);
  void setWorkspace(Workspace &workspace);
  void addProgram(const std::string &name);
  void deleteProgram(const std::string &name);
  void addSpectrum(const Spectrum &spectrum);
  void deleteSpectrum(const std::string &name);
  void setVisible(bool visible);

private:
  ModelRepository &models;
  Workspace *pWorkspace;
  GtkRevealer *revealer;
  GtkTreeView *navtree;
  GtkTreeStore *navtreeModel;

  void onProgramsItemActivate(GtkListBoxRow *row);
  void onSpectraItemActivate(GtkListBoxRow *row);
  void deleteSelected();
  bool findNavtreeNode(const char *path, const char *name, GtkTreeIter &iter, bool leaveInitialParent);
};
