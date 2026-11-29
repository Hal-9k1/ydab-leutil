#include "Navpane.hpp"

#include <gtk/gtk.h>
#include <string>
#include "ModelRepository.hpp"
#include "Workspace.hpp"
#include "UILoader.hpp"

Navpane::Navpane(const UILoader &ui, ModelRepository &models)
  : models(models)
{
  revealer = GTK_REVEALER(ui["navpane-revealer"]);
  stack = GTK_STACK(ui["navpane-stack"]);
  programs = GTK_WIDGET(ui["navpane-programs"]);
  programsItemContainer = GTK_LIST_BOX(ui["navpane-programs-items"]);
  spectra = GTK_WIDGET(ui["navpane-spectra"]);
  spectraItemContainer = GTK_LIST_BOX(ui["navpane-spectra-items"]);
}

void Navpane::selectProgram(const std::string &name)
{
  gtk_stack_set_visible_child(stack, programs);
  GtkWidget *widget = programsItems.at(name);
}

void Navpane::setWorkspace(Workspace &workspace)
{
  pWorkspace = &workspace;
}

void Navpane::addProgram(const std::string &name)
{
  // TODO create and parent widget
  programsItems.emplace(name, widget);
}

void Navpane::addSpectrum(const std::string &name)
{
  // TODO create and parent widget
  spectraItems.emplace(name, widget);
}

void Navpane::setVisible(bool visible)
{
  gtk_revealer_set_reveal_child(revealer, visible);
}
