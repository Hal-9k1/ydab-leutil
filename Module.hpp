#pragma once
#include <gtk/gtk.h>
#include <vector>
#include <cstdint>

class Module
{
public:
  Module(GtkWindow *parentWin);
  void openConfigDialog();
  bool sendCommands(const std::vector<std::uint8_t> buf);
  bool sendSignal(std::uint8_t data);
  bool sendCancel();

private:
  GtkWindow *parentWin;
  GtkWindow *win;
};
