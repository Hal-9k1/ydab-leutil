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
#include "res/refresh-symbolic.svg.xmlmin.hpp"

ProgramEditor::ProgramEditor(
  const UILoader &ui,
  ModelRepository &models,
  Navpane &navpane,
  Module &mod
) : models(models),
    navpane(navpane),
    mod(mod),
    canvas(GTK_DRAWING_AREA(ui["editor-canvas"])),
    centerViewAnim(GTK_WIDGET(canvas), 0.5f, true),
    filePathLabel(GTK_LABEL(ui["program-file-path"])),
    viewCenter{0, 0},
    viewZoom(0),
    preAnimViewCenter{0, 0}
{
  buttonAddResImage(
    GTK_BUTTON(ui["program-reset-module"]),
    pResourceFile_res_refresh_symbolic_svg_xmlmin,
    resourceLength_res_refresh_symbolic_svg_xmlmin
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
  curProgramName = name;
  gtk_widget_queue_draw(GTK_WIDGET(canvas));
}

void ProgramEditor::updatePath()
{
  std::string path = "[not saved]";
  if (
    curProgramName &&
    models.programExists(*curProgramName) &&
    models.getProgram(*curProgramName).getFilePath()
  ) {
    path = *models.getProgram(*curProgramName).getFilePath();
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
  Vec2 scale
  {
    std::fmaxf(1.0f, 1.0f / ar) * width,
    std::fmaxf(1.0f, ar) * height
  };
  ScaleOffset tfm
  {
    scale,
    {
      (viewCenter.x - 0.5f) * scale.x + width / 2,
      (viewCenter.y - 0.5f) * scale.y + height / 2
    }
  };
  if (curProgramName && models.programExists(*curProgramName))
  {
    Program &program = models.getProgram(*curProgramName);
    (void)program; // TODO
  }
  else
  {
    // TODO: Switch away from Cairo's "toy text API" to whatever GTK is linked with
    const char *text;
    cairo_text_extents_t extents;
    Vec2 centerPos = tfm.apply({0.5f, 0.5f});
    float x;
    float y;
    cairo_set_source_rgb(xr, 0.0f, 0.0f, 0.0f);
    cairo_select_font_face(xr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(xr, 16.0f);

    text = "Program is referenced by an open spectrum, but is not loaded.";
    cairo_text_extents(xr, text, &extents);
    x = centerPos.x - (float)(extents.width / 2 + extents.x_bearing);
    y = centerPos.y;
    cairo_move_to(xr, x, y);
    cairo_show_text(xr, text);
    y -= 1.2f * extents.y_bearing;
    text = "To edit or view, open the program from a file.";
    cairo_text_extents(xr, text, &extents);
    x = centerPos.x - (float)(extents.width / 2 + extents.x_bearing);
    cairo_move_to(xr, x, y);
    cairo_show_text(xr, text);
  }
}

void ProgramEditor::run()
{
  if (curProgramName && models.programExists(*curProgramName))
  {
    mod.sendCommands(models.getProgram(*curProgramName).encode());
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
