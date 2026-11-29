#include "SpectrumViewer.hpp"

#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "UILoader.hpp"
#include "Program.hpp"
#include "Spectrum.hpp"

SpectrumViewer::SpectrumViewer(const UILoader &ui, ModelRepository &models, Navpane &navpane)
  : models(models), navpane(navpane)
{
  canvas = GTK_DRAWING_AREA(ui["spectrum-canvas"]);
}

void SpectrumViewer::open(Spectrum &spectrum)
{
  pCurSpectrum = &spectrum;
  // TODO draw
}
