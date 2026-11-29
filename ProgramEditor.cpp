#include "ProgramEditor.hpp"

#include <gtk/gtk.h>
#include <string>

#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "UILoader.hpp"
#include "Program.hpp"


ProgramEditor::ProgramEditor(const UILoader &ui, ModelRepository &models, Navpane &navpane)
{
  canvas = GTK_DRAWING_AREA(ui["editor-canvas"]);
}

void ProgramEditor::open(Program &program)
{
  pCurProgram = &program;
  // TODO draw
}
