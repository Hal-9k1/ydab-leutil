#pragma once
#include <gtk/gtk.h>
#include <string>

class ModelRepository;
class Navpane;
class UILoader;
class Spectrum;

class SpectrumViewer
{
public:
  SpectrumViewer(const UILoader &ui, ModelRepository &models, Navpane &navpane);
  void open(Spectrum &spectrum);
  void updatePath();

private:
  ModelRepository &models;
  Navpane &navpane;
  Spectrum *pCurSpectrum;
  bool interactionMode;
  GtkDrawingArea *canvas;
  GtkLabel *filePathLabel;
  GdkCursor *cursorGrab;
  GdkCursor *cursorGrabbing;
  GdkCursor *cursorCrosshair;

  void onInteractionModeChange(bool mode);
  void zoomSpan(float min, float max);
  void zoomArea(float x0, float y0, float x1, float y1);
  void resetZoom();
  void jumpToProgram();
  void showAbsorbance(float min, float max);
  void hideAbsorbance();
  void scriptTransform();
};
