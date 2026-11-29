#include "Navpane.hpp"

#include <gtk/gtk.h>
#include <string>
#include <cstring>
#include <stdexcept>
#include "ModelRepository.hpp"
#include "Workspace.hpp"
#include "UILoader.hpp"

Navpane::Navpane(const UILoader &ui, ModelRepository &models)
  : models(models)
{
  revealer = GTK_REVEALER(ui["navpane-revealer"]);
  navtree = GTK_TREE_VIEW(ui["navpane"]);
  navtreeModel = gtk_tree_store_new(1, G_TYPE_STRING);
  gtk_tree_view_set_model(navtree, GTK_TREE_MODEL(navtreeModel));
}

Navpane::~Navpane()
{
  g_object_unref(navtreeModel);
}

void Navpane::selectProgram(const std::string &name)
{
  GtkTreeIter iter;
  if (!findNavtreeNode("0", name.data(), iter, true))
  {
    throw std::runtime_error("Navpane::selectProgram: did not find node");
  }
  GtkTreePath *path = gtk_tree_model_get_path(GTK_TREE_MODEL(navtreeModel), &iter);
  gtk_tree_view_set_cursor(navtree, path, nullptr, false);
  g_free(path);
}

void Navpane::setWorkspace(Workspace &workspace)
{
  pWorkspace = &workspace;
}

void Navpane::addProgram(const std::string &name)
{
  GtkTreeIter iter;
  // might exist already as a ghost program, addProgram just ensures the entry
  // exists even with no spectra
  if (!findNavtreeNode("0", name.data(), iter, true))
  {
    gtk_tree_store_append(navtreeModel, &iter, nullptr);
    gtk_tree_store_set(navtreeModel, &iter, 0, name.data(), -1);
  }
}

void Navpane::deleteProgram(const std::string &name)
{
  GtkTreeIter iter;
  if (!models.programExists(name))
  {
    throw std::runtime_error("Navpane::deleteProgram: not a real Program");
  }
  if (!findNavtreeNode("0", name.data(), iter, true))
  {
    throw std::runtime_error("Navpane::deleteProgram: did not find node");
  }
  gtk_tree_store_remove(navtreeModel, &iter);
}

void Navpane::addSpectrum(const Spectrum &spectrum)
{
  GtkTreeIter program;
  if (!findNavtreeNode("0", spectrum.getProgramName().data(), program, true))
  {
    // orphaned spectrum, create a ghost program
    gtk_tree_store_append(navtreeModel, &program, nullptr);
    gtk_tree_store_set(navtreeModel, &program, 0, spectrum.getProgramName().data(), -1);
  }
  GtkTreeIter experiment;
  bool foundExperiment = false;
  if (gtk_tree_model_iter_children(GTK_TREE_MODEL(navtreeModel), &experiment, &program))
  {
    char *firstExperimentPath = gtk_tree_model_get_string_from_iter(
      GTK_TREE_MODEL(navtreeModel),
      &experiment
    );
    foundExperiment = findNavtreeNode(
      firstExperimentPath,
      spectrum.getExperimentId().data(),
      experiment,
      false
    );
    g_free(firstExperimentPath);
  }
  if (!foundExperiment)
  {
    // create one
    gtk_tree_store_append(navtreeModel, &experiment, &program);
    gtk_tree_store_set(navtreeModel, &experiment, 0, spectrum.getExperimentId().data(), -1);
  }
  GtkTreeIter spectrumIter;
  gtk_tree_store_append(navtreeModel, &spectrumIter, &experiment);
  gtk_tree_store_set(navtreeModel, &spectrumIter, 0, spectrum.getName().data(), -1);
}

void Navpane::deleteSpectrum(const std::string &name)
{
  GtkTreeIter spectrum;
  if (!findNavtreeNode("0:0:0", name.data(), spectrum, true))
  {
    throw std::runtime_error("Navpane::deleteSpectrum: did not find node");
  }
  GtkTreeIter experimentId;
  gtk_tree_model_iter_parent(GTK_TREE_MODEL(navtreeModel), &experimentId, &spectrum);
  gtk_tree_store_remove(navtreeModel, &spectrum);
  if (gtk_tree_model_iter_n_children(GTK_TREE_MODEL(navtreeModel), &experimentId))
  {
    return;
  }
  GtkTreeIter program;
  gtk_tree_model_iter_parent(GTK_TREE_MODEL(navtreeModel), &program, &experimentId);
  gtk_tree_store_remove(navtreeModel, &experimentId);
  char *programName;
  gtk_tree_model_get(GTK_TREE_MODEL(navtreeModel), &program, 0, &programName, -1);
  bool programExists = !models.programExists(programName);
  g_free(programName);
  if (gtk_tree_model_iter_n_children(GTK_TREE_MODEL(navtreeModel), &program) || !programExists)
  {
    return;
  }
  gtk_tree_store_remove(navtreeModel, &program);
}

void Navpane::setVisible(bool visible)
{
  gtk_revealer_set_reveal_child(revealer, visible);
}

void Navpane::deleteSelected()
{
  // TODO
}

bool Navpane::findNavtreeNode(
  const char *path,
  const char *name,
  GtkTreeIter &iter,
  bool leaveInitialParent
) {
  char *initialParentPath;
  GtkTreeIter parent;
  if (!gtk_tree_model_get_iter_from_string(GTK_TREE_MODEL(navtreeModel), &iter, path))
  {
    return false;
  }
  gtk_tree_model_iter_parent(GTK_TREE_MODEL(navtreeModel), &parent, &iter);
  initialParentPath = gtk_tree_model_get_string_from_iter(GTK_TREE_MODEL(navtreeModel), &parent);
  char *nodeName;
  char *curParentPath;
  do
  {
    gtk_tree_model_iter_parent(GTK_TREE_MODEL(navtreeModel), &parent, &iter);
    curParentPath = gtk_tree_model_get_string_from_iter(GTK_TREE_MODEL(navtreeModel), &parent);
    if (strcmp(initialParentPath, curParentPath) && !leaveInitialParent)
    {
      break;
    }
    g_free(curParentPath);
    gtk_tree_model_get(GTK_TREE_MODEL(navtreeModel), &iter, 0, &nodeName, -1);
    bool match = strcmp(nodeName, name) == 0;
    g_free(nodeName);
    if (match)
    {
      g_free(initialParentPath);
      return true;
    }
  }
  while (gtk_tree_model_iter_next(GTK_TREE_MODEL(navtreeModel), &iter));
  g_free(initialParentPath);
  return false;
}
