#include "ProgramEditor.hpp"

#include <gtk/gtk.h>
#include <string>

#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "UILoader.hpp"
#include "Program.hpp"
#include "Spectrometer.hpp"
#include "res/refresh-symbolic.svg.hpp"

ProgramEditor::ProgramEditor(
  const UILoader &ui,
  ModelRepository &models,
  Navpane &navpane,
  Spectrometer &spec
) : models(models), navpane(navpane), spec(spec), pCurProgram(nullptr)
{
  canvas = GTK_DRAWING_AREA(ui["editor-canvas"]);
  filePathLabel = GTK_LABEL(ui["program-file-path"]);
  buttonAddResImage(
    GTK_BUTTON(ui["program-reset-module"]),
    pResourceFile_res_refresh_symbolic_svg,
    resourceLength_res_refresh_symbolic_svg
  );
  updatePath();
}

// TODO literally this whole class
void ProgramEditor::open(Program &program)
{
  pCurProgram = &program;
}

void ProgramEditor::openGhost(const std::string &name)
{
  (void)name;
}

void ProgramEditor::updatePath()
{
  std::string path = "[not saved]";
  if (pCurProgram && pCurProgram->getFilePath())
  {
    path = *pCurProgram->getFilePath();
  }
  setAbridgedLabel(filePathLabel, path);
}

void ProgramEditor::run()
{

}

void ProgramEditor::centerView()
{

}

void ProgramEditor::selectNextArbitrary()
{

}

void ProgramEditor::selectPoint(float x, float y)
{
  (void)x; (void)y;
}

void ProgramEditor::selectRect(float x0, float y0, float x1, float y1)
{
  (void)x0; (void)y0; (void)x1; (void)y1;
}

void ProgramEditor::selectBuffer()
{

}

void ProgramEditor::unselect()
{

}

void ProgramEditor::deleteSelection()
{

}

void ProgramEditor::duplicateSelection()
{

}
