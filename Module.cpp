#include "Module.hpp"

#include <gtk/gtk.h>
#include "UILoader.hpp"
#include "res/specConfigDialog.ui.hpp"

Module::Module(GtkWindow *parentWin)
  : parentWin(parentWin)
{ }

void Module::openConfigDialog()
{
  UILoader loader(pResourceFile_res_specConfigDialog_ui, resourceLength_res_specConfigDialog_ui);
}
