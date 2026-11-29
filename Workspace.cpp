#include "Workspace.hpp"

#include <gtk/gtk.h>
#include <string>

#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "UILoader.hpp"
#include "Program.hpp"
#include "Spectrum.hpp"

Workspace::Workspace(const UILoader &ui, ModelRepository &models, Navpane &navpane)
  : models(models), navpane(navpane)
{
  stack = GTK_STACK(ui["workspace-stack"]);
  viewer = GTK_WIDGET(ui["spectrum-viewer"]);
  viewerCanvas = GTK_DRAWING_AREA(ui["spectrum-canvas"]);
  editor = GTK_WIDGET(ui["program-editor"]);
  editorCanvas = GTK_DRAWING_AREA(ui["editor-canvas"]);
}

void Workspace::openSpectrum(const std::string &name)
{
  Spectrum &spectrum = models.getSpectrum(name);
  gtk_stack_set_visible_child(stack, viewer);
}

void Workspace::openProgram(const std::string &name)
{
  Program &program = models.getProgram(name);
  gtk_stack_set_visible_child(stack, editor);
}
