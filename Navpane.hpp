#pragma once
#include <gtk/gtk.h>
#include <string>
#include <unordered_map>

class Navpane
{
public:
  Navpane(const UILoader &ui, ModelRepository &models);
  void selectProgram(const std::string &name);
  void setWorkspace(Workspace &workspace);
  void addProgram(std::string &name);
  void addSpectrum(std::string &name);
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
};
