#pragma once
#include <gtk/gtk.h>
#include <string>
#include <unordered_map>
#include <utility>
#include <queue>
#include "ModelRepository.hpp"
#include "UILoader.hpp"
#include "Spectrum.hpp"

class Workspace;

class Navpane
{
public:
  Navpane(const UILoader &ui, ModelRepository &models);
  void setWorkspace(Workspace &workspace);
  void selectProgram(const std::string &name);
  void selectSpectrum(const Spectrum &spectrum);
  void addProgram(const std::string &name);
  void deleteProgram(const std::string &name);
  void addSpectrum(const Spectrum &spectrum);
  void deleteSpectrum(const Spectrum &spectrum);
  void toggle();
  void bindNotEmpty(GObject *dst, const char *dstProp);
  void bindIsProgramSelected(GObject *dst, const char *dstProp);
  void bindIsSpectrumSelected(GObject *dst, const char *dstProp);

private:
  template<typename T>
  using Tree = std::pair<GtkStringList *, std::unordered_map<std::string, T>>;

  ModelRepository &models;
  bool visible;
  bool inserting;
  Workspace *pWorkspace;
  GtkRevealer *revealer;
  GtkSingleSelection *selModel;
  GtkTreeListModel *treeListModel;
  Tree<Tree<GtkStringList *>> navtreeModel;
  std::unordered_map<gpointer, GtkStringList *> itemChildren;
  std::queue<GtkListItem *> deferredBindItems;

  GListModel *onTreeListExploreChildren(gpointer item);
  void onListItemSetup(GtkListItem *li);
  void onListItemBind(GtkListItem *li);
  void onListItemUnbind(GtkListItem *li);
  void onSelectionChange();
  void appendItemChildren(GtkStringList *list, GtkStringList *children);
  bool eraseStringListItem(GtkStringList *list, const std::string &str);
  void bindPendingItems();
};
