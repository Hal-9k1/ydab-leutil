#include <gtk/gtk.h>

#include "Lifecycle.hpp"
#include "UILoader.hpp"
#include "res/hellobtns.ui.hpp"

Lifecycle::Lifecycle(GtkApplication *app)
  : app(app)
{ }

void Lifecycle::init()
{
  UILoader loader(pResourceFile_res_hellobtns_ui, resourceLength_res_hellobtns_ui);
  gtk_window_set_application(GTK_WINDOW(loader["window"]), app);
  g_signal_connect_swapped(
    GTK_WIDGET(loader["quit"]),
    "clicked",
    G_CALLBACK(gtk_window_close),
    loader["window"]
  );
  gtk_menu_button_set_menu_model(GTK_MENU_BUTTON(loader["menuBtn"]), G_MENU_MODEL(loader["menu"]));
  gtk_widget_set_visible(GTK_WIDGET(loader["window"]), true);
  gtk_revealer_set_reveal_child(loader["navpane"], true);
}
