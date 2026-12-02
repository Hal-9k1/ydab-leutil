#pragma once
#include <gtk/gtk.h>
#include <string>
#include <unordered_map>
#include <utility>
#include <queue>
#include <optional>

class ModelRepository;
class UILoader;
class Workspace;
class Program;
class Spectrum;

class Navpane
{
public:
  Navpane(
    const UILoader &ui,
    ModelRepository &models,
    GdkPaintable *programIcon,
    GdkPaintable *spectrumIcon
  );
  void setWorkspace(Workspace &workspace);
  void selectProgram(const std::string &name);
  void selectSpectrum(const Spectrum &spectrum);
  void addProgram(const std::string &name);
  void deleteProgram(const std::string &name);
  void addSpectrum(const Spectrum &spectrum);
  void deleteSpectrum(const Spectrum &spectrum);
  void toggle();
  void bindNotEmpty(GObject *dst, const char *dstProp) const;
  void bindIsProgramSelected(GObject *dst, const char *dstProp) const;
  void bindIsSpectrumSelected(GObject *dst, const char *dstProp) const;
  void clear();

private:
  template<typename T>
  using Tree = std::pair<GtkStringList *, std::unordered_map<std::string, T>>;

  ModelRepository &models;
  bool visible;
  bool inserting;
  GdkPaintable *programIcon;
  GdkPaintable *spectrumIcon;
  GdkPaintable *experimentIcon;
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
  void onActivate(guint i);
  void appendItemChildren(GtkStringList *list, GtkStringList *children);
  bool eraseStringListItem(GtkStringList *list, const std::string &str);
  void bindPendingItems();
};
