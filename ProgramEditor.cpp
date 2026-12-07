#include "ProgramEditor.hpp"

#include <gtk/gtk.h>
#include <cstdint>
#include <string>
#include <memory>

#include "ModelRepository.hpp"
#include "Module.hpp"
#include "Navpane.hpp"
#include "Program.hpp"
#include "ScaleOffset.hpp"
#include "UILoader.hpp"
#include "Vec2.hpp"
#include "res/refresh-symbolic.svg.hpp"

ProgramEditor::ProgramEditor(
  const UILoader &ui,
  ModelRepository &models,
  Navpane &navpane,
  Module &mod
) : models(models),
    navpane(navpane),
    mod(mod),
    pCurProgramName(nullptr),
    canvas(GTK_DRAWING_AREA(ui["editor-canvas"])),
    centerViewAnim(GTK_WIDGET(canvas), 0.5f, true),
    filePathLabel(GTK_LABEL(ui["program-file-path"]))
{
  buttonAddResImage(
    GTK_BUTTON(ui["program-reset-module"]),
    pResourceFile_res_refresh_symbolic_svg,
    resourceLength_res_refresh_symbolic_svg
  );
  gtk_drawing_area_set_draw_func(
    canvas,
    +[](GtkDrawingArea *, cairo_t *xr, int width, int height, gpointer userdata)
    {
      static_cast<ProgramEditor *>(userdata)->onDraw(xr, width, height);
    },
    this,
    nullptr
  );
  updatePath();
}

// TODO literally this whole class
void ProgramEditor::open(const std::string &name)
{
  pCurProgramName = &name;
}

void ProgramEditor::updatePath()
{
  std::string path = "[not saved]";
  if (
    pCurProgramName &&
    models.programExists(*pCurProgramName) &&
    models.getProgram(*pCurProgramName).getFilePath()
  ) {
    path = *models.getProgram(*pCurProgramName).getFilePath();
  }
  setAbridgedLabel(filePathLabel, path);
}

void ProgramEditor::onDraw(cairo_t *xr, int width, int height)
{
  if (centerViewAnim.isActive())
  {
    float f = 1.0f - centerViewAnim.getProgress();
    viewCenter.x = f * preAnimViewCenter.x;
    viewCenter.y = f * preAnimViewCenter.y;
  }
  float ar = (float)width / height;
  ScaleOffset tfm
  {
    {
      std::fmaxf(1.0f, 1.0f / ar) * width,
      std::fmaxf(1.0f, ar) * height
    },
    viewCenter
  };
  if (pCurProgramName && models.programExists(*pCurProgramName))
  {
    Program &program = models.getProgram(*pCurProgramName);
    (void)program; // TODO
  }
  else
  {
    // TODO: Switch away from Cairo's "toy text API" to whatever GTK is linked with
    cairo_select_font_face(xr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(xr, 52.0f);
    const char *text = "Program is referenced by an open spectrum, but is not loaded.\n"
      "To edit or view, open the program from a file.";
    cairo_text_extents_t extents;
    cairo_text_extents(xr, text, &extents);
    Vec2 pos = tfm.apply({
      0.5f - (float)(extents.width / 2 + extents.x_bearing),
      0.5f - (float)(extents.height / 2 + extents.y_bearing)
    });
    cairo_move_to(xr, pos.x, pos.y);
    cairo_show_text(xr, text);
  }
}

void ProgramEditor::run()
{
  if (pCurProgramName && models.programExists(*pCurProgramName))
  {
    mod.sendCommands(models.getProgram(*pCurProgramName).encode());
  }
  else
  {
    throw std::logic_error("Cannot run ghost program");
  }
}

void ProgramEditor::centerView()
{
  preAnimViewCenter = viewCenter;
  centerViewAnim.start();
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
