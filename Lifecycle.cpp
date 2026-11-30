#include "Lifecycle.hpp"

#include <gtk/gtk.h>
#include <memory>
#include "UILoader.hpp"
#include "Navpane.hpp"
#include "Workspace.hpp"
#include "ModelRepository.hpp"
#include "Spectrometer.hpp"
#include "res/main.ui.hpp"

template <void (Lifecycle::*M)()>
static void callback(GSimpleAction *, GVariant *, gpointer userdata)
{
  (static_cast<Lifecycle *>(userdata)->*M)();
}

Lifecycle::Lifecycle(GtkApplication *app)
  : app(app)
{ }

void Lifecycle::init()
{
  UILoader ui(pResourceFile_res_main_ui, resourceLength_res_main_ui);
  gtk_window_set_application(GTK_WINDOW(ui["window"]), app);
  gtk_menu_button_set_menu_model(GTK_MENU_BUTTON(ui["menuBtn"]), G_MENU_MODEL(ui["menu"]));
  pNavpane = std::make_unique<Navpane>(ui, models);
  pWorkspace = std::make_unique<Workspace>(ui, models, *pNavpane, spectrometer);
  pNavpane->setWorkspace(*pWorkspace);

  GActionEntry actions[]
  {
    { "showNavPane", nullptr, "b", "true", nullptr, {0}},
    { "openProgram", callback<&Lifecycle::onOpenProgram>, nullptr, nullptr, nullptr, {0}},
    { "openSpectrum", callback<&Lifecycle::onOpenSpectrum>, nullptr, nullptr, nullptr, {0}},
    { "closeAll", callback<&Lifecycle::onCloseAll>, nullptr, nullptr, nullptr, {0}},
    { "specConfig", callback<&Lifecycle::onSpecConfig>, nullptr, nullptr, nullptr, {0}},
    { "help", callback<&Lifecycle::onHelp>, nullptr, nullptr, nullptr, {0}},
    { "about", callback<&Lifecycle::onAbout>, nullptr, nullptr, nullptr, {0}}
  };
  g_action_map_add_action_entries(G_ACTION_MAP(app), actions, G_N_ELEMENTS(actions), this);
  gtk_widget_set_visible(GTK_WIDGET(ui["window"]), true);
  gtk_window_present(GTK_WINDOW(ui["window"]));
}


void Lifecycle::onOpenProgram()
{

}

void Lifecycle::onOpenSpectrum()
{

}

void Lifecycle::onCloseAll()
{

}

void Lifecycle::onSpecConfig()
{

}

void Lifecycle::onHelp()
{

}

void Lifecycle::onAbout()
{

}
