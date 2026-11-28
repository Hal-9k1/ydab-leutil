#include <gtk/gtk.h>

#include "Lifecycle.hpp"

int main(int argc, char *argv[]) {
  // Create a new application
  GtkApplication *app = gtk_application_new(
    "org.yonderdynamics.YdabLeutil",
    G_APPLICATION_DEFAULT_FLAGS
  );
  Lifecycle lc(app);
  g_signal_connect(app, "activate", G_CALLBACK(+[](GtkApplication *, gpointer pUser)
  {
    static_cast<Lifecycle *>(pUser)->init();
  }), &lc);
  return g_application_run(G_APPLICATION(app), argc, argv);
}

