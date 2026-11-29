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
  stackCtrl = GTK_STACK_SWITCHER(ui["navpane-stack-switcher"]);
  stack = GTK_STACK(ui["navpane-stack"]);
  programs = GTK_WIDGET(ui["navpane-programs"]);
  programsItemContainer = GTK_LIST_BOX(ui["navpane-programs-items"]);
  g_signal_connect(programsItemContainer, "row-activated", G_CALLBACK(
    +[](GtkListBox *, GtkListBoxRow *row, gpointer self)
    {
      static_cast<Navpane *>(self)->onProgramsItemActivate(row);
    },
    this
  );
  spectra = GTK_WIDGET(ui["navpane-spectra"]);
  spectraItemContainer = GTK_LIST_BOX(ui["navpane-spectra-items"]);
  g_signal_connect(spectraItemContainer, "row-activated", G_CALLBACK(
    +[](GtkListBox *, GtkListBoxRow *row, gpointer self)
    {
      static_cast<Navpane *>(self)->onSpectraItemActivate(row);
    },
    this
  );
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
  GtkWidget *widget = gtk_label_new(name.data())
  gtk_container_add(programsItemContainer, widget);
  programsItems.emplace(name, widget);
}

void Navpane::deleteProgram(const std::string &name)
{
  gtk_widget_destroy(programsItems.at(name));
  programsItems.erase(name);
}

void Navpane::addSpectrum(const std::string &name)
{
  GtkWidget *widget = gtk_label_new(name.data())
  gtk_container_add(spectraItemContainer, widget);
  spectraItems.emplace(name, widget);
}

void Navpane::deleteSpectrum(const std::string &name)
{
  gtk_widget_destroy(spectraItems.at(name));
  spectraItems.erase(name);
}

void Navpane::setVisible(bool visible)
{
  gtk_revealer_set_reveal_child(revealer, visible);
}

void Navpane::onProgramsItemActivate(GtkListBoxRow *row)
{
  gtk_list_box_row_get_child(row)
}

void Navpane::onSpectraItemActivate(GtkListBoxRow *row)
{

}

void Navpane::deleteSelected()
{
  // TODO
}
