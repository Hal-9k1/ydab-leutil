#include "Navpane.hpp"

#include <gtk/gtk.h>
#include <string>
#include <cstring>
#include <stdexcept>
#include "ModelRepository.hpp"
#include "Workspace.hpp"
#include "UILoader.hpp"

static bool eraseStringListItem(GtkStringList *list, const std::string &str)
{
  guint i = gtk_string_list_find(list, str.data());
  if (i == G_MAXUINT)
  {
    return false;
  }
  gtk_string_list_splice(list, i, 1, nullptr);
  return true;
}

Navpane::Navpane(const UILoader &ui, ModelRepository &models)
  : models(models)
{
  revealer = GTK_REVEALER(ui["navpane-revealer"]);
  GtkListView *navtree = GTK_LIST_VIEW(ui["navpane"]);
  navtreeModel.first = gtk_string_list_new(nullptr);
  treeListModel = gtk_tree_list_model_new(
    G_LIST_MODEL(navtreeModel.first),
    false,
    true,
    +[](gpointer item, gpointer userdata)
    {
      return static_cast<Navpane *>(userdata)->onTreeListExploreChildren(item);
    },
    this,
    nullptr
  );
  selModel = gtk_single_selection_new(G_LIST_MODEL(treeListModel));
  GtkListItemFactory *itemFactory = gtk_signal_list_item_factory_new();
  g_signal_connect(
    itemFactory,
    "setup",
    G_CALLBACK(+[](GtkSignalListItemFactory *, GtkListItem *li, gpointer userdata)
    {
      return static_cast<Navpane *>(userdata)->onListItemSetup(li);
    }),
    this
  );
  g_signal_connect(
    itemFactory,
    "bind",
    G_CALLBACK(+[](GtkSignalListItemFactory *, GtkListItem *li, gpointer userdata)
    {
      return static_cast<Navpane *>(userdata)->onListItemBind(li);
    }),
    this
  );
  gtk_list_view_set_model(navtree, GTK_SELECTION_MODEL(selModel));
  gtk_list_view_set_factory(navtree, itemFactory);
}

void Navpane::selectProgram(const std::string &name)
{
  GtkTreeListRow *row = gtk_tree_list_model_get_child_row(
    treeListModel,
    gtk_string_list_find(navtreeModel.first, name.data())
  );
  gtk_single_selection_set_selected(selModel, gtk_tree_list_row_get_position(row));
  g_free(row);
}

void Navpane::setWorkspace(Workspace &workspace)
{
  pWorkspace = &workspace;
}

void Navpane::addProgram(const std::string &name)
{
  gtk_string_list_append(navtreeModel.first, name.data());
  navtreeModel.second[name].first = gtk_string_list_new(nullptr);
}

void Navpane::deleteProgram(const std::string &name)
{
  guint i = gtk_string_list_find(navtreeModel.first, name.data());
  if (i == G_MAXUINT)
  {
    throw std::runtime_error("Program not found");
  }
  gtk_string_list_remove(navtreeModel.first, i);
}

void Navpane::addSpectrum(const Spectrum &spectrum)
{
  if (gtk_string_list_find(navtreeModel.first, spectrum.getProgramName().data()) == G_MAXUINT)
  {
    addProgram(spectrum.getProgramName());
  }
  Tree<GtkStringList *> &experiments = navtreeModel.second.at(spectrum.getProgramName());
  if (gtk_string_list_find(experiments.first, spectrum.getExperimentId().data()) == G_MAXUINT)
  {
    gtk_string_list_append(experiments.first, spectrum.getExperimentId().data());
    experiments.second[spectrum.getExperimentId()] = gtk_string_list_new(nullptr);
  }
  GtkStringList *spectra = experiments.second.at(spectrum.getExperimentId());
  if (gtk_string_list_find(spectra, spectrum.getName().data()) != G_MAXUINT)
  {
    throw std::runtime_error("Spectrum already added");
  }
  gtk_string_list_append(spectra, spectrum.getName().data());
}

void Navpane::deleteSpectrum(const Spectrum &spectrum)
{
  if (!navtreeModel.second.count(spectrum.getProgramName()))
  {
    throw std::runtime_error("Spectrum has unknown program (including ghost programs)");
  }
  Tree<GtkStringList *> experiments = navtreeModel.second.at(spectrum.getProgramName());
  if (!experiments.second.count(spectrum.getExperimentId()))
  {
    throw std::runtime_error("Spectrum has unknown experiment ID");
  }
  GtkStringList *spectra = experiments.second.at(spectrum.getExperimentId());
  if (!eraseStringListItem(spectra, spectrum.getName()))
  {
    throw std::runtime_error("Spectrum not found in experiment");
  }
  if (g_list_model_get_n_items(G_LIST_MODEL(spectra)))
  {
    return;
  }
  g_object_unref(spectra);
  experiments.second.erase(spectrum.getExperimentId());
  if (!eraseStringListItem(experiments.first, spectrum.getExperimentId()))
  {
    // But was found in map...?
    throw std::logic_error("Experiment ID not found in key list");
  }
  if (
    g_list_model_get_n_items(G_LIST_MODEL(experiments.first)) ||
    models.programExists(spectrum.getProgramName())
  ) {
    return;
  }
  // Erase ghost programs if containing no experiments
  navtreeModel.second.erase(spectrum.getProgramName());
  if (!eraseStringListItem(navtreeModel.first, spectrum.getProgramName()))
  {
    throw std::runtime_error("Program name not found in key list");
  }
}

void Navpane::setVisible(bool visible)
{
  gtk_revealer_set_reveal_child(revealer, visible);
}

void Navpane::deleteSelected()
{
  // TODO
}

GListModel *Navpane::onTreeListExploreChildren(gpointer item)
{
  const char *node = gtk_string_object_get_string(GTK_STRING_OBJECT(item));
  (void)node;
  return nullptr; // TODO
}

void Navpane::onListItemSetup(GtkListItem *li)
{
  // TODO
}

void Navpane::onListItemBind(GtkListItem *li)
{
  // TODO
}
