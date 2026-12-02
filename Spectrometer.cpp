#include "Spectrometer.hpp"

#include <gtk/gtk.h>
#include "UILoader.hpp"
#include "res/specConfigDialog.ui.hpp"

Spectrometer::Spectrometer(GtkWindow *parentWin)
  : parentWin(parentWin)
{ }

void Spectrometer::openConfigDialog()
{
  UILoader loader(pResourceFile_res_specConfigDialog_ui, resourceLength_res_specConfigDialog_ui);
}
