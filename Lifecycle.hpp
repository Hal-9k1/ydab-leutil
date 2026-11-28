#pragma once
#include <gtk/gtk.h>

class Lifecycle
{
public:
  Lifecycle(GtkApplication *app);
  void init();

private:
  GtkApplication *app;
};
