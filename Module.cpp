#include "Module.hpp"

#include <gtk/gtk.h>
#include "UILoader.hpp"
#include "res/specConfigDialog.ui.xmlmin.hpp"

Module::Module(GtkWindow *parentWin)
  : parentWin(parentWin)
{ }

void Module::openConfigDialog() const
{
  UILoader loader(
    pResourceFile_res_specConfigDialog_ui_xmlmin,
    resourceLength_res_specConfigDialog_ui_xmlmin
  );
  GtkWindow *dialog = GTK_WINDOW(loader["msgbox"]);
  gtk_window_set_transient_for(dialog, parentWin);
  // TODO populate config dialog and add handlers here
  gtk_window_present(dialog);
}

bool Module::sendCommands(const std::vector<std::uint8_t> buf)
{
  // TODO ros2 stuff
  (void)buf;
  return false;
}

bool Module::sendSignal(std::uint8_t data)
{
  (void)data;
  return false;
}

bool Module::sendCancel()
{
  return false;
}
