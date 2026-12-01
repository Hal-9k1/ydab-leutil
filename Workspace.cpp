#include "Workspace.hpp"

#include <gtk/gtk.h>
#include <string>

#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "UILoader.hpp"
#include "Program.hpp"
#include "Spectrum.hpp"
#include "SpectrumViewer.hpp"
#include "ProgramEditor.hpp"
#include "Spectrometer.hpp"

Workspace::Workspace(
  const UILoader &ui,
  ModelRepository &models,
  Navpane &navpane,
  Spectrometer &spec
) : models(models),
    navpane(navpane),
    viewer(ui, models, navpane),
    editor(ui, models, navpane, spec)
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
