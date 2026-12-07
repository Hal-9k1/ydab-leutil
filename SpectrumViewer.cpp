#include "SpectrumViewer.hpp"

#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "UILoader.hpp"
#include "Program.hpp"
#include "Spectrum.hpp"
#include "res/color-symbolic.svg.xmlmin.hpp"
#include "res/loupe-plus-symbolic.svg.xmlmin.hpp"
#include "res/loupe-reset-symbolic.svg.xmlmin.hpp"
#include "res/hand-simplified-symbolic.svg.xmlmin.hpp"
#include "res/settings-symbolic.svg.xmlmin.hpp"
#include "res/code-symbolic.svg.xmlmin.hpp"

#define MODE_PAN true
#define MODE_ZOOM false

SpectrumViewer::SpectrumViewer(const UILoader &ui, ModelRepository &models, Navpane &navpane)
  : models(models), navpane(navpane), pCurSpectrum(nullptr)
{
  canvas = GTK_DRAWING_AREA(ui["spectrum-canvas"]);
  filePathLabel = GTK_LABEL(ui["spectrum-file-path"]);
  cursorGrab = gdk_cursor_new_from_name("grab", nullptr);
  cursorGrabbing = gdk_cursor_new_from_name("grabbing", nullptr);
  cursorCrosshair = gdk_cursor_new_from_name("crosshair", nullptr);
  buttonAddResImage(
    GTK_BUTTON(ui["spectrum-absorbance"]),
    pResourceFile_res_color_symbolic_svg_xmlmin,
    resourceLength_res_color_symbolic_svg_xmlmin
  );
  buttonAddResImage(
    GTK_BUTTON(ui["spectrum-pan"]),
    pResourceFile_res_hand_simplified_symbolic_svg_xmlmin,
    resourceLength_res_hand_simplified_symbolic_svg_xmlmin
  );
  buttonAddResImage(
    GTK_BUTTON(ui["spectrum-zoom"]),
    pResourceFile_res_loupe_plus_symbolic_svg_xmlmin,
    resourceLength_res_loupe_plus_symbolic_svg_xmlmin
  );
  buttonAddResImage(
    GTK_BUTTON(ui["spectrum-reset-zoom"]),
    pResourceFile_res_loupe_reset_symbolic_svg_xmlmin,
    resourceLength_res_loupe_reset_symbolic_svg_xmlmin
  );
  buttonAddResImage(
    GTK_BUTTON(ui["spectrum-spectrometer"]),
    pResourceFile_res_settings_symbolic_svg_xmlmin,
    resourceLength_res_settings_symbolic_svg_xmlmin
  );
  buttonAddResImage(
    GTK_BUTTON(ui["spectrum-transform"]),
    pResourceFile_res_code_symbolic_svg_xmlmin,
    resourceLength_res_code_symbolic_svg_xmlmin
  );
  g_signal_connect(
    ui["spectrum-pan"],
    "toggled",
    G_CALLBACK(+[](GtkToggleButton *btn, gpointer userdata)
    {
      static_cast<SpectrumViewer *>(userdata)->onInteractionModeChange(
        gtk_toggle_button_get_active(btn)
      );
    }),
    this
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
  onInteractionModeChange(MODE_PAN);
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

void SpectrumViewer::onInteractionModeChange(bool mode)
{
  gtk_widget_set_cursor(GTK_WIDGET(canvas), mode == MODE_PAN ? cursorGrab : cursorCrosshair);
  interactionMode = mode;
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
