#include "Lifecycle.hpp"

#include <gtk/gtk.h>
#include <memory>
#include "UILoader.hpp"
#include "Navpane.hpp"
#include "Workspace.hpp"
#include "ModelRepository.hpp"
#include "Spectrometer.hpp"
#include "res/hellobtns.ui.hpp"

Lifecycle::Lifecycle(GtkApplication *app)
  : app(app)
{ }

void Lifecycle::init()
{
  UILoader ui(pResourceFile_res_hellobtns_ui, resourceLength_res_hellobtns_ui);
  gtk_window_set_application(GTK_WINDOW(ui["window"]), app);
  gtk_menu_button_set_menu_model(GTK_MENU_BUTTON(ui["menuBtn"]), G_MENU_MODEL(ui["menu"]));
  pNavpane = std::make_unique<Navpane>(ui, models);
  pWorkspace = std::make_unique<Workspace>(ui, models, *pNavpane, spectrometer);
  pNavpane->setWorkspace(*pWorkspace);
  gtk_widget_set_visible(GTK_WIDGET(ui["window"]), true);
}
