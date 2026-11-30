#pragma once
#include <gtk/gtk.h>
#include <memory>
#include "ModelRepository.hpp"
#include "Workspace.hpp"
#include "Navpane.hpp"
#include "Spectrometer.hpp"

class Lifecycle
{
public:
  Lifecycle(GtkApplication *app);
  void init();

private:
  GtkApplication *app;
  ModelRepository models;
  Spectrometer spectrometer;
  GtkWindow *win;
  std::unique_ptr<Workspace> pWorkspace;
  std::unique_ptr<Navpane> pNavpane;

  void onToggleNavpane();
  void onNewProgram();
  void onOpenGeneric();
  void onOpenProgram();
  void onOpenSpectrum();
  void onCloseAll();
  void onUnloadActive();
  void onDeleteActive();
  void onSaveActive();
  void onSpecConfig();
  void onAbsConfig();
  void onHelp();
  void onAbout();
};
