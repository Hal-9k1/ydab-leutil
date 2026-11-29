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
  GtkDrawingArea *canvas;
  Spectrum *pCurSpectrum;
};
