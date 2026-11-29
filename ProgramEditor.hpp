#pragma once
#include <gtk/gtk.h>
#include <string>

#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "UILoader.hpp"
#include "Program.hpp"

class ProgramEditor
{
public:
  ProgramEditor(const UILoader &ui, ModelRepository &models, Navpane &navpane);
  void open(Program &program);

private:
  GtkDrawingArea *canvas;
  Program *pCurProgram;
};
