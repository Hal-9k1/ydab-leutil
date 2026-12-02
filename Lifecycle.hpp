#pragma once
#include <gtk/gtk.h>
#include <memory>
#include <fstream>
#include "MessageBox.hpp"
#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "Spectrometer.hpp"
#include "Workspace.hpp"

class Lifecycle;

struct DialogIntent
{
  Lifecycle *pLifecycle;
  bool isSave;
  std::fstream file;
  enum
  {
    ANY,
    PROGRAM,
    SPECTRUM,
  } type;
};

class Lifecycle
{
public:
  Lifecycle(GtkApplication *app);
  void init();
  void onDialogComplete(DialogIntent &di);

private:
  GtkApplication *app;
  ModelRepository models;
  Spectrometer spectrometer;
  GtkWindow *win;
  std::unique_ptr<MessageBox> pMsgBox;
  std::unique_ptr<Workspace> pWorkspace;
  std::unique_ptr<Navpane> pNavpane;
  GtkFileDialog *chooseObjectDialog;
  GtkFileDialog *chooseProgramDialog;
  GtkFileDialog *chooseSpectrumDialog;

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
