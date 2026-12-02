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
  viewerContainer = GTK_WIDGET(ui["spectrum-viewer"]);
  editorContainer = GTK_WIDGET(ui["program-editor"]);
}

void Workspace::openSpectrum(const std::string &name)
{
  viewer.open(models.getSpectrum(name));
  gtk_stack_set_visible_child(stack, viewerContainer);
}

void Workspace::openProgram(const std::string &name)
{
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
  return std::nullopt; // TODO
}

std::optional<std::string> Workspace::getActiveSpectrumName() const
{
  return std::nullopt;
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
  gtk_box_append(tabContainer, GTK_WIDGET(loader["tab"]));
  gtk_label_set_label(GTK_LABEL(loader["label"]), tab.first.c_str());
  gtk_image_set_from_paintable(GTK_IMAGE(loader["icon"]), tab.second ? programIcon : spectrumIcon);
  activateTab(tabs.size() - 1);
}

void Workspace::onTabClick(GtkWidget *src)
{
  (void)src; // TODO
}

void Workspace::onTabClose(GtkWidget *src)
{
  (void)src;
}

void Workspace::activateTab(int i)
{
  (void)i;
}
