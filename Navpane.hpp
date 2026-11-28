#pragma once
#include <gtk/gtk.h>
#include <string>

class Navpane
{
public:
  Navpane();
  void selectProgram(const std::string &name);
};
