#pragma once
#include <gtk/gtk.h>
#include <string>

#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "UILoader.hpp"
#include "Program.hpp"
#include "Spectrum.hpp"

class SpectrumViewer
{
public:
  SpectrumViewer(const UILoader &ui, ModelRepository &models, Navpane &navpane);
  void open(Spectrum &spectrum);

private:
  ModelRepository &models;
  Navpane &navpane;
  GtkDrawingArea *canvas;
  Spectrum *pCurSpectrum;

  void trash();
  void zoomSpan(float min, float max);
  void zoomArea(float x0, float y0, float x1, float y1);
  void resetZoom();
  void jumpToProgram();
  void save();
  void open();
  void showAbsorbance(float min, float max);
  void hideAbsorbance();
};
