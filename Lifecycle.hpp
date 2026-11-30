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
  std::unique_ptr<Workspace> pWorkspace;
  std::unique_ptr<Navpane> pNavpane;

  void onOpenProgram();
  void onOpenSpectrum();
  void onCloseAll();
  void onSpecConfig();
  void onHelp();
  void onAbout();
};
