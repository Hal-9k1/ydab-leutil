#pragma once
#include <gtk/gtk.h>

class Module
{
public:
  Module(GtkWindow *parentWin);
  void openConfigDialog();

private:
  GtkWindow *parentWin;
  GtkWindow *win;
};
