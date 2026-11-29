#pragma once
#include <gtk/gtk.h>
#include <string>

#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "UILoader.hpp"
#include "Program.hpp"
#include "Command.hpp"
#include "Spectrometer.hpp"

class ProgramEditor
{
public:
  ProgramEditor(
    const UILoader &ui,
    ModelRepository &models,
    Navpane &navpane,
    Spectrometer &spec
  );
  void open(Program &program);

private:
  ModelRepository &models;
  Navpane &navpane;
  Spectrometer &spec;
  GtkDrawingArea *canvas;
  Program *pCurProgram;
  std::vector<Command *> selection;
  std::vector<Command> transientSelection;
  
  void trash();
  void run();
  void save();
  void open();
  void centerView();
  void selectNextArbitrary();
  void selectPoint(float x, float y);
  void selectRect(float x0, float y0, float x1, float y1);
  void selectBuffer();
  void unselect();
  void deleteSelection();
  void duplicateSelection();
};
