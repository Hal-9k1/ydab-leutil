#include <gtk/gtk.h>

Lifecycle::Lifecycle(GtkApplication *app)
  : app(app)
{ }

void Lifecycle::init()
{
  GtkWidget *window = gtk_application_window_new(app);
  gtk_window_set_default_size(GTK_WINDOW(window), 800, 600);
  GtkWidget *button = gtk_button_new_with_label("Hello, World!");
  g_signal_connect_swapped(button, "clicked", G_CALLBACK(gtk_window_close), window);
  gtk_window_set_child(GTK_WINDOW(window), button);
  gtk_window_present(GTK_WINDOW(window));
}
