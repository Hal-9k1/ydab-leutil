#pragma once
#include <gtk/gtk.h>
#include <string>
#include <optional>
#include <memory>
#include "Command.hpp"
#include "Animation.hpp"
#include "Vec2.hpp"

class ModelRepository;
class Navpane;
class UILoader;
class Program;
class Module;

class ProgramEditor
{
public:
  ProgramEditor(
    const UILoader &ui,
    ModelRepository &models,
    Navpane &navpane,
    Module &mod
  );
  void open(const std::string &name);
  void updatePath();

private:
  ModelRepository &models;
  Navpane &navpane;
  Module &mod;
  GtkDrawingArea *canvas;
  Animation centerViewAnim;
  GtkLabel *filePathLabel;
  Vec2 viewCenter;
  float viewZoom;
  Vec2 preAnimViewCenter;
  std::optional<std::string> curProgramName;
  std::vector<Command *> selection;
  std::vector<Command> transientSelection;
  
  void onDraw(cairo_t *xr, int width, int height);
  void run();
  void centerView();
  void selectNextArbitrary();
  void selectPoint(float x, float y);
  void selectRect(float x0, float y0, float x1, float y1);
  void selectBuffer();
  void unselect();
  void deleteSelection();
  void duplicateSelection();
};
