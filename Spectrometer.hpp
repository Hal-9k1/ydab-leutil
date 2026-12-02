#pragma once
#include <gtk/gtk.h>

class Spectrometer
{
public:
  Spectrometer(GtkWindow *parentWin);
  void openConfigDialog();

private:
  GtkWindow *parentWin;
  GtkWindow *win;
};
