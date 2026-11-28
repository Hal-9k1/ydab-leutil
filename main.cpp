#include <gtk/gtk.h>

static void on_activate(GtkApplication *app) {
  GtkWidget *window = gtk_application_window_new(app);
  gtk_window_set_default_size(GTK_WINDOW(window), 800, 600);
  GtkWidget *button = gtk_button_new_with_label("Hello, World!");
  g_signal_connect_swapped(button, "clicked", G_CALLBACK(gtk_window_close), window);
  gtk_window_set_child(GTK_WINDOW(window), button);
  gtk_window_present(GTK_WINDOW(window));
}

int main (int argc, char *argv[]) {
  // Create a new application
  GtkApplication *app = gtk_application_new(
    "org.yonderdynamics.YdabLeutil",
    G_APPLICATION_DEFAULT_FLAGS
  );
  g_signal_connect(app, "activate", G_CALLBACK(on_activate), nullptr);
  return g_application_run(G_APPLICATION(app), argc, argv);
}

