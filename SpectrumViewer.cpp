#include "SpectrumViewer.hpp"

#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "UILoader.hpp"
#include "Program.hpp"
#include "Spectrum.hpp"
#include "res/color-symbolic.svg.hpp"
#include "res/loupe-large-symbolic.svg.hpp"
#include "res/settings-symbolic.svg.hpp"
#include "res/code-symbolic.svg.hpp"

SpectrumViewer::SpectrumViewer(const UILoader &ui, ModelRepository &models, Navpane &navpane)
  : models(models), navpane(navpane), pCurSpectrum(nullptr)
{
  canvas = GTK_DRAWING_AREA(ui["spectrum-canvas"]);
  filePathLabel = GTK_LABEL(ui["spectrum-file-path"]);
  buttonAddResImage(
    GTK_BUTTON(ui["spectrum-absorbance"]),
    pResourceFile_res_color_symbolic_svg,
    resourceLength_res_color_symbolic_svg
  );
  buttonAddResImage(
    GTK_BUTTON(ui["spectrum-reset-zoom"]),
    pResourceFile_res_loupe_large_symbolic_svg,
    resourceLength_res_loupe_large_symbolic_svg
  );
  buttonAddResImage(
    GTK_BUTTON(ui["spectrum-spectrometer"]),
    pResourceFile_res_settings_symbolic_svg,
    resourceLength_res_settings_symbolic_svg
  );
  buttonAddResImage(
    GTK_BUTTON(ui["spectrum-transform"]),
    pResourceFile_res_code_symbolic_svg,
    resourceLength_res_code_symbolic_svg
  );
  g_signal_connect(
    ui["spectrum-reset-zoom"],
    "clicked",
    G_CALLBACK(+[](GtkButton *, gpointer userdata)
    {
      static_cast<SpectrumViewer *>(userdata)->resetZoom();
    }),
    this
  );
  g_signal_connect(
    ui["spectrum-transform"],
    "clicked",
    G_CALLBACK(+[](GtkButton *, gpointer userdata)
    {
      static_cast<SpectrumViewer *>(userdata)->scriptTransform();
    }),
    this
  );
  updatePath();
}

void SpectrumViewer::open(Spectrum &spectrum)
{
  pCurSpectrum = &spectrum;
  // TODO draw
}

void SpectrumViewer::updatePath()
{
  std::string path = "[not saved]";
  if (pCurSpectrum && pCurSpectrum->getFilePath())
  {
    path = *pCurSpectrum->getFilePath();
  }
  setAbridgedLabel(filePathLabel, path);
}

void SpectrumViewer::zoomSpan(float min, float max)
{
  (void)min; (void)max;
}

void SpectrumViewer::zoomArea(float x0, float y0, float x1, float y1)
{
  (void)x0; (void)y0; (void)x1; (void)y1;
}

void SpectrumViewer::resetZoom()
{

}

void SpectrumViewer::jumpToProgram()
{

}

void SpectrumViewer::showAbsorbance(float min, float max)
{
  (void)min; (void)max;
}

void SpectrumViewer::hideAbsorbance()
{

}

void SpectrumViewer::scriptTransform()
{

}
