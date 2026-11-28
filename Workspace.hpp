#pragma once
#include <gtk/gtk.h>
#include <string>

class Workspace
{
public:
  Workspace();
  void openSpectrum(const std::string &name);
  void openProgram(const std::string &name);
};
