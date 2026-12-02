#include "Navpane.hpp"

#include <gtk/gtk.h>
#include <string>
#include <cstring>
#include <optional>
#include <stdexcept>
#include "ModelRepository.hpp"
#include "Workspace.hpp"
#include "UILoader.hpp"
#include "res/navpaneItem.ui.hpp"
#include "res/text2-symbolic.svg.hpp"

#define DEPTH_PROGRAM 0
#define DEPTH_EXPERIMENT 1
#define DEPTH_SPECTRUM 2

static int uintToBool(GBinding *, const GValue *from, GValue *to, gpointer)
{
  g_value_set_boolean(to, (bool)g_value_get_uint(from));
  return (int)true;
}

static int uintToNotBool(GBinding *, const GValue *from, GValue *to, gpointer)
{
  g_value_set_boolean(to, !(bool)g_value_get_uint(from));
  return (int)true;
}

static int treeRowToDepthMatch(GBinding *, const GValue *from, GValue *to, gpointer userdata)
{
  guint matchDepth = GPOINTER_TO_UINT(userdata);
  GtkTreeListRow *row = GTK_TREE_LIST_ROW(g_value_get_object(from));
  guint depth = row ? gtk_tree_list_row_get_depth(row) : 0;
  g_value_set_boolean(to, depth == matchDepth);
  return (int)true;
}

Navpane::Navpane(const UILoader &ui, ModelRepository &models)
  : models(models), visible(true), inserting(false)
{
  revealer = GTK_REVEALER(ui["navpane-revealer"]);
  GtkListView *navtree = GTK_LIST_VIEW(ui["navpane"]);
  navtreeModel.first = gtk_string_list_new(nullptr);
  treeListModel = gtk_tree_list_model_new(
    G_LIST_MODEL(navtreeModel.first),
    false,
    false,
    +[](gpointer item, gpointer userdata)
    {
      return static_cast<Navpane *>(userdata)->onTreeListExploreChildren(item);
    },
    this,
    nullptr
  );
  selModel = gtk_single_selection_new(G_LIST_MODEL(treeListModel));
  g_signal_connect(
    selModel,
    "selection-changed",
    G_CALLBACK(+[](GtkSelectionModel *, guint, guint, gpointer userdata)
    {
      static_cast<Navpane *>(userdata)->onSelectionChange();
    }),
    this
  );
  GtkListItemFactory *itemFactory = gtk_signal_list_item_factory_new();
  g_signal_connect(
    itemFactory,
    "setup",
    G_CALLBACK(+[](GtkSignalListItemFactory *, GtkListItem *li, gpointer userdata)
    {
      static_cast<Navpane *>(userdata)->onListItemSetup(li);
    }),
    this
  );
  g_signal_connect(
    itemFactory,
    "bind",
    G_CALLBACK(+[](GtkSignalListItemFactory *, GtkListItem *li, gpointer userdata)
    {
      static_cast<Navpane *>(userdata)->onListItemBind(li);
    }),
    this
  );
  g_signal_connect(
    itemFactory,
    "unbind",
    G_CALLBACK(+[](GtkSignalListItemFactory *, GtkListItem *li, gpointer userdata)
    {
      static_cast<Navpane *>(userdata)->onListItemUnbind(li);
    }),
    this
  );
  buttonAddResImage(
    GTK_BUTTON(ui["navpane-rename"]),
    pResourceFile_res_text2_symbolic_svg,
    resourceLength_res_text2_symbolic_svg
  );
  gtk_list_view_set_model(navtree, GTK_SELECTION_MODEL(selModel));
  gtk_list_view_set_factory(navtree, itemFactory);
  bindNotEmpty(G_OBJECT(ui["navpane-rename"]), "sensitive");
}

void Navpane::selectProgram(const std::string &name)
{
  visible = true;
  gtk_revealer_set_reveal_child(revealer, visible);
  GtkTreeListRow *row = gtk_tree_list_model_get_child_row(
    treeListModel,
    gtk_string_list_find(navtreeModel.first, name.data())
  );
  gtk_single_selection_set_selected(selModel, gtk_tree_list_row_get_position(row));
  //g_free(row);
}

void Navpane::selectSpectrum(const Spectrum &spectrum)
{
  visible = true;
  gtk_revealer_set_reveal_child(revealer, visible);
  GtkTreeListRow *programRow = gtk_tree_list_model_get_child_row(
    treeListModel,
    gtk_string_list_find(navtreeModel.first, spectrum.getProgramName().data())
  );
  gtk_tree_list_row_set_expanded(programRow, true);
  auto programTree = navtreeModel.second.at(spectrum.getProgramName());
  GtkTreeListRow *experimentRow = gtk_tree_list_row_get_child_row(
    programRow,
    gtk_string_list_find(programTree.first, spectrum.getExperimentId().data())
  );
  gtk_tree_list_row_set_expanded(experimentRow, true);
  auto spectrumList = programTree.second.at(spectrum.getExperimentId());
  GtkTreeListRow *spectrumRow = gtk_tree_list_row_get_child_row(
    experimentRow,
    gtk_string_list_find(spectrumList, spectrum.getName().data())
  );
  gtk_single_selection_set_selected(selModel, gtk_tree_list_row_get_position(spectrumRow));
  //g_free(spectrumRow);
  //g_free(experimentRow);
  //g_free(programRow);
}

void Navpane::setWorkspace(Workspace &workspace)
{
  pWorkspace = &workspace;
}

void Navpane::addProgram(const std::string &name)
{
  // PROBLEM: updating the list immediately calls onTreeListExploreChildren, but appendItemChildren
  // hasn't been called yet
  inserting = true;
  gtk_string_list_append(navtreeModel.first, name.data());
  navtreeModel.second[name].first = gtk_string_list_new(nullptr);
  appendItemChildren(navtreeModel.first, navtreeModel.second[name].first);
  inserting = false;
  bindPendingItems();
}

void Navpane::deleteProgram(const std::string &name)
{
  if (!eraseStringListItem(navtreeModel.first, name))
  {
    throw std::runtime_error("Program not found");
  }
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
    inserting = true;
    gtk_string_list_append(experiments.first, spectrum.getExperimentId().data());
    experiments.second[spectrum.getExperimentId()] = gtk_string_list_new(nullptr);
    appendItemChildren(experiments.first, experiments.second[spectrum.getExperimentId()]);
    inserting = false;
    bindPendingItems();
  }
  GtkStringList *spectra = experiments.second.at(spectrum.getExperimentId());
  if (gtk_string_list_find(spectra, spectrum.getName().data()) != G_MAXUINT)
  {
    throw std::runtime_error("Spectrum already added");
  }
  inserting = true;
  gtk_string_list_append(spectra, spectrum.getName().data());
  appendItemChildren(spectra, nullptr);
  inserting = false;
  bindPendingItems();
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

void Navpane::toggle()
{
  visible = !visible;
  gtk_revealer_set_reveal_child(revealer, visible);
}

void Navpane::bindNotEmpty(GObject *dst, const char *dstProp) const
{
  g_object_bind_property_full(
    treeListModel,
    "n-items",
    dst,
    dstProp,
    (GBindingFlags)(G_BINDING_DEFAULT | G_BINDING_SYNC_CREATE),
    uintToBool,
    nullptr,
    nullptr,
    nullptr
  );
}

void Navpane::bindIsProgramSelected(GObject *dst, const char *dstProp) const
{
  g_object_bind_property_full(
    selModel,
    "selected-item",
    dst,
    dstProp,
    (GBindingFlags)(G_BINDING_DEFAULT | G_BINDING_SYNC_CREATE),
    treeRowToDepthMatch,
    nullptr,
    GUINT_TO_POINTER(DEPTH_PROGRAM),
    nullptr
  );
}

std::optional<std::string> Navpane::getSelectedProgramName() const
{
  GtkTreeListRow *row = gtk_tree_list_model_get_row(
    treeListModel,
    gtk_single_selection_get_selected(selModel)
  );
  if (!row)
  {
    return std::nullopt;
  }
  if (gtk_tree_list_row_get_depth(row) != DEPTH_PROGRAM)
  {
    g_object_unref(row);
    return std::nullopt;
  }
  GtkStringObject *strObj = GTK_STRING_OBJECT(gtk_tree_list_row_get_item(row));
  std::string ret = gtk_string_object_get_string(strObj);
  g_object_unref(strObj);
  g_object_unref(row);
  return ret;
}

void Navpane::bindIsSpectrumSelected(GObject *dst, const char *dstProp) const
{
  g_object_bind_property_full(
    selModel,
    "selected-item",
    dst,
    dstProp,
    (GBindingFlags)(G_BINDING_DEFAULT | G_BINDING_SYNC_CREATE),
    treeRowToDepthMatch,
    nullptr,
    GUINT_TO_POINTER(DEPTH_SPECTRUM),
    nullptr
  );
}

Spectrum *Navpane::getSelectedSpectrum() const
{
  GtkTreeListRow *row = gtk_tree_list_model_get_row(
    treeListModel,
    gtk_single_selection_get_selected(selModel)
  );
  if (!row)
  {
    return nullptr;
  }
  if (gtk_tree_list_row_get_depth(row) != DEPTH_SPECTRUM)
  {
    g_object_unref(row);
    return nullptr;
  }
  GtkStringObject *strObj = GTK_STRING_OBJECT(gtk_tree_list_row_get_item(row));
  Spectrum *ret = &models.getSpectrum(gtk_string_object_get_string(strObj));
  g_object_unref(strObj);
  g_object_unref(row);
  return ret;
}

void Navpane::clear()
{
  // TODO
}

GListModel *Navpane::onTreeListExploreChildren(gpointer item)
{
  GListModel *children = G_LIST_MODEL(itemChildren.at(item));
  if (children)
  {
    g_object_ref(children);
  }
  return children;
}

void Navpane::onListItemSetup(GtkListItem *li)
{
  gtk_list_item_set_activatable(li, false);
  UILoader loader(pResourceFile_res_navpaneItem_ui, resourceLength_res_navpaneItem_ui);
  gtk_list_item_set_child(li, GTK_WIDGET(loader["item"]));
}

void Navpane::onListItemBind(GtkListItem *li)
{
  if (inserting)
  {
    deferredBindItems.push(li);
    g_object_ref(li);
    return;
  }
  GtkTreeExpander *expander = GTK_TREE_EXPANDER(gtk_list_item_get_child(li));
  GtkWidget *box = GTK_WIDGET(gtk_tree_expander_get_child(expander));
  //GtkImage *icon = GTK_IMAGE(gtk_widget_get_first_child(box));
  GtkLabel *label = GTK_LABEL(gtk_widget_get_last_child(box));
  GtkTreeListRow *row = GTK_TREE_LIST_ROW(gtk_list_item_get_item(li));
  gtk_tree_expander_set_list_row(expander, row);
  GtkStringObject *labelObj = GTK_STRING_OBJECT(gtk_tree_list_row_get_item(row));
  GtkStringList *children = itemChildren.at(labelObj);
  if (children)
  {
    GBinding *binding = g_object_bind_property_full(
      itemChildren.at(labelObj),
      "n-items",
      expander,
      "hide-expander",
      G_BINDING_SYNC_CREATE,
      uintToNotBool,
      nullptr,
      nullptr,
      nullptr
    );
    g_object_ref(binding);
    g_object_set_data_full(G_OBJECT(li), "countExpanderBinding", G_OBJECT(binding), g_object_unref);
  }
  else
  {
    gtk_tree_expander_set_hide_expander(expander, true);
  }
  const char *labelText = gtk_string_object_get_string(labelObj);
  gtk_label_set_text(label, labelText);
  g_object_unref(labelObj);
  gtk_list_item_set_selectable(li, gtk_tree_list_row_get_depth(row) != DEPTH_EXPERIMENT);
  gtk_list_item_set_focusable(li, gtk_tree_list_row_get_depth(row) != DEPTH_EXPERIMENT);
}

void Navpane::onListItemUnbind(GtkListItem *li)
{
  GBinding *binding = G_BINDING(g_object_steal_data(G_OBJECT(li), "countExpanderBinding"));
  if (binding)
  {
    g_binding_unbind(binding);
    g_object_unref(binding);
  }
}

void Navpane::onSelectionChange()
{
  GtkTreeListRow *row = GTK_TREE_LIST_ROW(gtk_single_selection_get_selected_item(selModel));
  if (!row)
  {
    return;
  }
  guint depth = gtk_tree_list_row_get_depth(row);
  GtkStringObject *strObj = GTK_STRING_OBJECT(gtk_tree_list_row_get_item(row));
  const char *str = gtk_string_object_get_string(strObj);
  if (depth == DEPTH_PROGRAM)
  {
    pWorkspace->openProgram(str);
  }
  else if (depth == DEPTH_SPECTRUM)
  {
    pWorkspace->openSpectrum(str);
  }
  g_object_unref(strObj);
}

void Navpane::appendItemChildren(GtkStringList *list, GtkStringList *children)
{
  GtkStringObject *item = GTK_STRING_OBJECT(g_list_model_get_item(
    G_LIST_MODEL(list),
    g_list_model_get_n_items(G_LIST_MODEL(list)) - 1
  ));
  itemChildren[item] = children;
  g_object_unref(item);
}

bool Navpane::eraseStringListItem(GtkStringList *list, const std::string &str)
{
  guint i = gtk_string_list_find(list, str.data());
  if (i == G_MAXUINT)
  {
    return false;
  }
  itemChildren.erase(g_list_model_get_item(G_LIST_MODEL(list), i));
  gtk_string_list_splice(list, i, 1, nullptr);
  return true;
}

void Navpane::bindPendingItems()
{
  if (inserting)
  {
    throw std::logic_error("Still inserting");
  }
  for (; !deferredBindItems.empty(); deferredBindItems.pop())
  {
    onListItemBind(deferredBindItems.front());
    g_object_unref(deferredBindItems.front());
  }
}
