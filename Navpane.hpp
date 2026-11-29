#pragma once
#include <gtk/gtk.h>
#include <string>
#include <unordered_map>
#include "ModelRepository.hpp"
#include "UILoader.hpp"

class Workspace;

class Navpane
{
public:
  Navpane(const UILoader &ui, ModelRepository &models);
  void selectProgram(const std::string &name);
  void setWorkspace(Workspace &workspace);
  void addProgram(const std::string &name);
  void deleteProgram(const std::string &name);
  void addSpectrum(const std::string &name);
  void deleteSpectrum(const std::string &name);
  void setVisible(bool visible);

private:
  ModelRepository &models;
  Workspace *pWorkspace;
  GtkRevealer *revealer;
  GtkStack *stack;
  GtkWidget *programs;
  GtkListBox *programsItemContainer;
  std::unordered_map<std::string, GtkWidget *> programsItems;
  GtkWidget *spectra;
  GtkListBox *spectraItemContainer;
  std::unordered_map<std::string, GtkWidget *> spectraItems;

  void onProgramsItemActivate(GtkListBoxRow *row);
  void onSpectraItemActivate(GtkListBoxRow *row);
  void deleteSelected();
};
