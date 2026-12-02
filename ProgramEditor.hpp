#pragma once
#include <gtk/gtk.h>
#include <string>
#include "Command.hpp"

class ModelRepository;
class Navpane;
class UILoader;
class Program;
class Spectrometer;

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
  void openGhost(const std::string &name);
  void updatePath();

private:
  ModelRepository &models;
  Navpane &navpane;
  Spectrometer &spec;
  GtkDrawingArea *canvas;
  GtkLabel *filePathLabel;
  Program *pCurProgram;
  std::vector<Command *> selection;
  std::vector<Command> transientSelection;
  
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
