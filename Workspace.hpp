#pragma once
#include <gtk/gtk.h>
#include <optional>
#include <string>
#include <utility>
#include <vector>
#include "SpectrumViewer.hpp"
#include "ProgramEditor.hpp"

class Navpane;
class Spectrometer;
class ModelRepository;
class UILoader;
class Spectrum;

class Workspace
{
public:
  Workspace(
    const UILoader &ui,
    ModelRepository &models,
    Navpane &navpane,
    GdkPaintable *programIcon,
    GdkPaintable *spectrumIcon,
    Spectrometer &hpp
  );
  void openSpectrum(const std::string &name);
  void openProgram(const std::string &name);
  void closeSpectrumIfOpen(const std::string &name);
  void closeProgramIfOpen(const std::string &name);
  void closeAll();
  void updateSpectrumFilePath();
  void updateProgramFilePath();
  std::optional<std::string> getActiveProgramName() const;
  std::optional<std::string> getActiveSpectrumName() const;

private:
  // Tab.second: true program, false spectrum
  using Tab = std::pair<std::string, bool>;
  ModelRepository &models;
  Navpane &navpane;
  GdkPaintable *programIcon;
  GdkPaintable *spectrumIcon;
  SpectrumViewer viewer;
  ProgramEditor editor;
  int activeTab;
  GtkStack *stack;
  GtkBox *tabContainer;
  GtkWidget *viewerContainer;
  GtkWidget *editorContainer;
  GtkWidget *emptyContainer;
  std::vector<Tab> tabs;

  void activateOrCreateTab(Tab tab);
  void onTabClick(GtkWidget *src);
  void onTabClose(GtkWidget *src);
  void activateTab(int i);
  int getTabIndexByWidget(GtkWidget *widget);
  GtkWidget *getTabWidgetByIndex(int i);
};
