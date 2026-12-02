#include "Workspace.hpp"

#include <gtk/gtk.h>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "UILoader.hpp"
#include "Program.hpp"
#include "Spectrum.hpp"
#include "SpectrumViewer.hpp"
#include "ProgramEditor.hpp"
#include "Spectrometer.hpp"
#include "res/workspaceTab.ui.hpp"

#define NONE_ACTIVE -1

Workspace::Workspace(
  const UILoader &ui,
  ModelRepository &models,
  Navpane &navpane,
  GdkPaintable *programIcon,
  GdkPaintable *spectrumIcon,
  Spectrometer &spec
) : models(models),
    navpane(navpane),
    programIcon(programIcon),
    spectrumIcon(spectrumIcon),
    viewer(ui, models, navpane),
    editor(ui, models, navpane, spec),
    activeTab(NONE_ACTIVE)
{
  stack = GTK_STACK(ui["workspace-stack"]);
  tabContainer = GTK_BOX(ui["workspace-tabs"]);
  viewerContainer = GTK_WIDGET(ui["spectrum-viewer"]);
  editorContainer = GTK_WIDGET(ui["program-editor"]);
  emptyContainer = GTK_WIDGET(ui["empty-container"]);
  gtk_stack_set_visible_child(stack, emptyContainer);
}

void Workspace::openSpectrum(const std::string &name)
{
  activateOrCreateTab({name, false});
  viewer.open(models.getSpectrum(name));
  gtk_stack_set_visible_child(stack, viewerContainer);
}

void Workspace::openProgram(const std::string &name)
{
  activateOrCreateTab({name, true});
  if (models.programExists(name))
  {
    editor.open(models.getProgram(name));
  }
  else
  {
    editor.openGhost(name);
  }
  gtk_stack_set_visible_child(stack, editorContainer);
}

std::optional<std::string> Workspace::getActiveProgramName() const
{
  if (activeTab == NONE_ACTIVE || !tabs[activeTab].second)
  {
    return std::nullopt;
  }
  return tabs[activeTab].first;
}

std::optional<std::string> Workspace::getActiveSpectrumName() const
{
  if (activeTab == NONE_ACTIVE || tabs[activeTab].second)
  {
    return std::nullopt;
  }
  return tabs[activeTab].first;
}

void Workspace::activateOrCreateTab(Tab tab)
{
  for (int i = 0; i < (int)tabs.size(); ++i)
  {
    if (tabs[i] == tab)
    {
      activateTab(i);
      return;
    }
  }
  tabs.push_back(tab);
  UILoader loader(pResourceFile_res_workspaceTab_ui, resourceLength_res_workspaceTab_ui);
  gtk_label_set_label(GTK_LABEL(loader["label"]), tab.first.c_str());
  gtk_image_set_from_paintable(GTK_IMAGE(loader["icon"]), tab.second ? programIcon : spectrumIcon);
  g_signal_connect(
    loader["tab"],
    "clicked",
    G_CALLBACK(+[](GtkButton *src, gpointer userdata)
    {
      static_cast<Workspace *>(userdata)->onTabClick(GTK_WIDGET(src));
    }),
    this
  );
  g_signal_connect(
    loader["close"],
    "clicked",
    G_CALLBACK(+[](GtkButton *src, gpointer userdata)
    {
      static_cast<Workspace *>(userdata)->onTabClose(GTK_WIDGET(src));
    }),
    this
  );
  gtk_box_append(tabContainer, GTK_WIDGET(loader["tab"]));
  activateTab(tabs.size() - 1);
}

void Workspace::onTabClick(GtkWidget *src)
{
  Tab tab = tabs[getTabIndexByWidget(src)];
  if (tab.second)
  {
    openProgram(tab.first);
  }
  else
  {
    openSpectrum(tab.first);
  }
}

void Workspace::onTabClose(GtkWidget *src)
{
  g_print("close");
  gtk_box_remove(tabContainer, gtk_widget_get_parent(gtk_widget_get_parent(src)));
}

void Workspace::activateTab(int i)
{
  if (activeTab != NONE_ACTIVE)
  {
    gtk_widget_remove_css_class(GTK_WIDGET(getTabWidgetByIndex(activeTab)), "toggle");
  }
  activeTab = i;
  gtk_widget_add_css_class(getTabWidgetByIndex(i), "toggle");
}

int Workspace::getTabIndexByWidget(GtkWidget *widget)
{
  int i = 0;
  GtkWidget *iter = gtk_widget_get_first_child(GTK_WIDGET(tabContainer));
  while (iter && iter != widget)
  {
    ++i;
    iter = gtk_widget_get_next_sibling(iter);
  }
  if (!iter)
  {
    throw std::logic_error("Tab container child not found in tab container?!");
  }
  return i;
}

GtkWidget *Workspace::getTabWidgetByIndex(int i)
{
  GtkWidget *iter = gtk_widget_get_first_child(GTK_WIDGET(tabContainer));
  for (int j = 0; j < i && iter; ++j)
  {
    iter = gtk_widget_get_next_sibling(iter);
  }
  if (!iter)
  {
    throw std::logic_error("Invalid tab index");
  }
  return iter;
}
