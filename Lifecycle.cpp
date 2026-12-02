#include "Lifecycle.hpp"

#include <gtk/gtk.h>
#include <memory>
#include <fstream>
#include <string>
#include <optional>
#include "MessageBox.hpp"
#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "Spectrometer.hpp"
#include "Workspace.hpp"
#include "UILoader.hpp"
#include "Program.hpp"
#include "Spectrum.hpp"
#include "res/main.ui.hpp"
#include "res/dialogs.ui.hpp"
#include "res/charge-symbolic.svg.hpp"
#include "res/list-symbolic.svg.hpp"

template <void (Lifecycle::*M)()>
static void callback(GSimpleAction *, GVariant *, gpointer userdata)
{
  (static_cast<Lifecycle *>(userdata)->*M)();
}

static void dialogCallback(GObject *src, GAsyncResult *res, gpointer userdata)
{
  DialogIntent *pObj = static_cast<DialogIntent *>(userdata);
  GFile *file = nullptr;
  std::ios_base::openmode mode;
  if (pObj->isSave)
  {
    file = gtk_file_dialog_save_finish(GTK_FILE_DIALOG(src), res, nullptr);
    mode = std::ios_base::out | std::ios_base::trunc | std::ios_base::binary;
  }
  else
  {
    file = gtk_file_dialog_open_finish(GTK_FILE_DIALOG(src), res, nullptr);
    mode = std::ios_base::in | std::ios_base::binary;
  }
  if (file)
  {
    char *path = g_file_get_path(file);
    if (path)
    {
      pObj->file.open(path, mode);
      g_free(path);
      pObj->pLifecycle->onDialogComplete(*pObj);
    }
  }
  delete pObj;
}

Lifecycle::Lifecycle(GtkApplication *app)
  : app(app)
{ }

// Forcing default definition to happen here prevents incomplete type errors from unique_ptr
Lifecycle::~Lifecycle() = default;

void Lifecycle::init()
{
  UILoader ui(pResourceFile_res_main_ui, resourceLength_res_main_ui);
  win = GTK_WINDOW(ui["window"]);
  gtk_window_set_application(win, app);
  gtk_menu_button_set_menu_model(GTK_MENU_BUTTON(ui["menuBtn"]), G_MENU_MODEL(ui["menu"]));
  pMsgBox = std::make_unique<MessageBox>(win);
  GdkPaintable *programIcon = createResTexture(
    pResourceFile_res_list_symbolic_svg,
    resourceLength_res_list_symbolic_svg
  );
  GdkPaintable *spectrumIcon = createResTexture(
    pResourceFile_res_charge_symbolic_svg,
    resourceLength_res_charge_symbolic_svg
  );
  pNavpane = std::make_unique<Navpane>(ui, models, programIcon, spectrumIcon);
  pWorkspace = std::make_unique<Workspace>(
    ui,
    models,
    *pNavpane,
    programIcon,
    spectrumIcon,
    spectrometer
  );
  pNavpane->setWorkspace(*pWorkspace);

  GActionMap *map = G_ACTION_MAP(app);
  static GActionEntry actions[]
  {
    { "showNavPane", callback<&Lifecycle::onToggleNavpane>, nullptr, "true", nullptr, {0}},
    { "newProgram", callback<&Lifecycle::onNewProgram>, nullptr, nullptr, nullptr, {0}},
    { "open", callback<&Lifecycle::onOpenGeneric>, nullptr, nullptr, nullptr, {0}},
    { "openProgram", callback<&Lifecycle::onOpenProgram>, nullptr, nullptr, nullptr, {0}},
    { "openSpectrum", callback<&Lifecycle::onOpenSpectrum>, nullptr, nullptr, nullptr, {0}},
    { "closeAll", callback<&Lifecycle::onCloseAll>, nullptr, nullptr, nullptr, {0}},
    { "unloadAll", callback<&Lifecycle::onUnloadAll>, nullptr, nullptr, nullptr, {0}},
    { "unloadActive", callback<&Lifecycle::onUnloadActive>, nullptr, nullptr, nullptr, {0}},
    { "deleteActive", callback<&Lifecycle::onDeleteActive>, nullptr, nullptr, nullptr, {0}},
    { "saveActive", callback<&Lifecycle::onSaveActive>, nullptr, nullptr, nullptr, {0}},
    { "specConfig", callback<&Lifecycle::onSpecConfig>, nullptr, nullptr, nullptr, {0}},
    { "absConfig", callback<&Lifecycle::onAbsConfig>, nullptr, nullptr, nullptr, {0}},
    { "help", callback<&Lifecycle::onHelp>, nullptr, nullptr, nullptr, {0}},
    { "about", callback<&Lifecycle::onAbout>, nullptr, nullptr, nullptr, {0}}
  };
  g_action_map_add_action_entries(map, actions, G_N_ELEMENTS(actions), this);
  pNavpane->bindNotEmpty(G_OBJECT(g_action_map_lookup_action(map, "closeAll")), "enabled");
  pNavpane->bindNotEmpty(G_OBJECT(g_action_map_lookup_action(map, "unloadActive")), "enabled");
  pNavpane->bindNotEmpty(G_OBJECT(g_action_map_lookup_action(map, "deleteActive")), "enabled");
  pNavpane->bindNotEmpty(G_OBJECT(g_action_map_lookup_action(map, "saveActive")), "enabled");

  UILoader dialogs(pResourceFile_res_dialogs_ui, resourceLength_res_dialogs_ui);
  chooseObjectDialog = GTK_FILE_DIALOG(dialogs["chooseAll"]);
  g_object_ref(chooseObjectDialog);
  chooseProgramDialog = GTK_FILE_DIALOG(dialogs["chooseProgram"]);
  g_object_ref(chooseProgramDialog);
  chooseSpectrumDialog = GTK_FILE_DIALOG(dialogs["chooseSpectrum"]);
  g_object_ref(chooseSpectrumDialog);

  gtk_widget_set_visible(GTK_WIDGET(win), true);
  gtk_window_present(win);

  // TESTING
  pNavpane->addProgram(models.createProgram("foobar").getName());
  pNavpane->addProgram("bazber");
  pNavpane->addProgram(models.createProgram("bordon").getName());
  pNavpane->addProgram("ganerp");
  pNavpane->addSpectrum(models.createSpectrum(
    "the first one",
    "001",
    "foobar"
  ));
  pNavpane->addSpectrum(models.createSpectrum(
    "the first one",
    "001",
    "ganerp"
  ));
  pNavpane->addSpectrum(models.createSpectrum(
    "the second one",
    "001",
    "foobar"
  ));
  Spectrum &spec = models.createSpectrum(
    "the first one",
    "002",
    "foobar"
  );
  pNavpane->addSpectrum(spec);
  pNavpane->addSpectrum(models.createSpectrum(
    "the first one",
    "001",
    "bordon"
  ));
  pNavpane->selectSpectrum(spec);
  //pMsgBox->pushMessage("Hello");
  //pMsgBox->pushMessage("World");
  //pMsgBox->pushMessage("How");
  //pMsgBox->pushMessage("Are");
  //pMsgBox->pushMessage("You");
  //pMsgBox->pushMessage("Doing");
}

void Lifecycle::onToggleNavpane()
{
  pNavpane->toggle();
}

void Lifecycle::onNewProgram()
{
  const std::string &name = models.createProgram("New Program").getName();
  pNavpane->addProgram(name);
  pNavpane->selectProgram(name);
}

void Lifecycle::onOpenGeneric()
{
  gtk_file_dialog_open(
    chooseObjectDialog,
    win,
    nullptr,
    dialogCallback,
    new DialogIntent { this, false, {}, DialogIntent::ANY }
  );
}

void Lifecycle::onOpenProgram()
{
  gtk_file_dialog_open(
    chooseProgramDialog,
    win,
    nullptr,
    dialogCallback,
    new DialogIntent { this, false, {}, DialogIntent::PROGRAM }
  );
}

void Lifecycle::onOpenSpectrum()
{
  gtk_file_dialog_open(
    chooseSpectrumDialog,
    win,
    nullptr,
    dialogCallback,
    new DialogIntent { this, false, {}, DialogIntent::SPECTRUM }
  );
}

void Lifecycle::onDialogComplete(DialogIntent &intent)
{
  if (!intent.file.is_open())
  {
    return; // user canceled dialog
  }
  if (intent.isSave)
  {
    if (intent.type == DialogIntent::PROGRAM)
    {
      std::optional<std::string> programName = pWorkspace->getActiveProgramName();
      if (!programName)
      {
        pMsgBox->pushMessage("Failed to save program: program is no longer selected");
        return;
      }
      if (!models.programExists(*programName))
      {
        pMsgBox->pushMessage("Failed to save program: program is not loaded");
        return;
      }
      models.getProgram(*programName).saveTo(intent.file);
    }
    else
    {
      std::optional<std::string> specName = pWorkspace->getActiveSpectrumName();
      if (!specName)
      {
        pMsgBox->pushMessage("Failed to save spectrum: spectrum is no longer selected");
        return;
      }
      models.getSpectrum(*specName).saveTo(intent.file);
    }
  }
  else
  {
    std::string programName;
    if (intent.type != DialogIntent::SPECTRUM)
    {
      programName = readProgramFileHeader(intent.file);
      if (programName.empty())
      {
        if (intent.type == DialogIntent::ANY)
        {
          // failed to read header, hopefully it's a spectrum
          intent.type = DialogIntent::SPECTRUM;
        }
        else
        {
          pMsgBox->pushMessage("Failed to parse program file: bad or missing YPF header");
          return;
        }
      }
      else if (intent.type == DialogIntent::ANY)
      {
        // successfully read the header, treat it as a program
        intent.type = DialogIntent::PROGRAM;
      }
    }
    if (intent.type == DialogIntent::PROGRAM)
    {
      Program &program = models.createProgram(programName);
      program.loadFromFileBody(intent.file);
      pNavpane->addProgram(program.getName());
      pNavpane->selectProgram(program.getName());
    }
    else
    {
      std::string programName;
      std::string experimentId;
      std::string name;
      bool success = getSpectrumDetails(intent.file, programName, experimentId, name);
      if (!success)
      {
        pMsgBox->pushMessage("Failed to parse spectrum file");
        return;
      }
      Spectrum &spectrum = models.createSpectrum(name, experimentId, programName);
      pNavpane->addSpectrum(spectrum);
    }
  }
}

void Lifecycle::onCloseAll()
{
  pWorkspace->closeAll();
}

void Lifecycle::onUnloadAll()
{
  models.clear();
  pNavpane->clear();
}

void Lifecycle::onUnloadActive()
{
  std::optional<std::string> name = pWorkspace->getActiveProgramName();
  if (name)
  {
    pWorkspace->closeProgramIfOpen(*name);
    pNavpane->deleteProgram(*name);
    models.removeProgram(*name);
    return;
  }
  name = pWorkspace->getActiveSpectrumName();
  if (name)
  {
    pWorkspace->closeSpectrumIfOpen(*name);
    pNavpane->deleteSpectrum(models.getSpectrum(*name));
    models.removeSpectrum(*name);
    return;
  }
}

void Lifecycle::onDeleteActive()
{
  std::optional<std::string> name = pWorkspace->getActiveProgramName();
  std::optional<std::string> path;
  if (name)
  {
    if (!models.programExists(*name))
    {
      return;
    }
    path = models.getProgram(*name).getFilePath();
  }
  else
  {
    name = pWorkspace->getActiveSpectrumName();
    if (!name)
    {
      return;
    }
    path = models.getSpectrum(*name).getFilePath();
  }
  if (!path)
  {
    return;
  }
  // TODO deletePath(path);
}

void Lifecycle::onSaveActive()
{
  std::optional<std::string> name = pWorkspace->getActiveProgramName();
  if (name && models.programExists(*name))
  {
    gtk_file_dialog_save(
      chooseProgramDialog,
      win,
      nullptr,
      dialogCallback,
      new DialogIntent { this, true, {}, DialogIntent::PROGRAM }
    );
    return;
  }
  name = pWorkspace->getActiveSpectrumName();
  if (name)
  {
    gtk_file_dialog_save(
      chooseSpectrumDialog,
      win,
      nullptr,
      dialogCallback,
      new DialogIntent { this, true, {}, DialogIntent::SPECTRUM }
    );
  }
}

void Lifecycle::onSpecConfig()
{

}

void Lifecycle::onAbsConfig()
{

}

void Lifecycle::onHelp()
{
  g_app_info_launch_default_for_uri(
    "https://github.com/Hal-9k1/ydab-leutil/blob/main/README.txt",
    nullptr,
    nullptr
  );
}

void Lifecycle::onAbout()
{
  gtk_show_about_dialog(
    win,
    "program-name", gtk_window_get_title(win),
    "website", "https://yonderdynamics.org",
    "comments", "Editor and executor for science module command buffers (\"programs\").",
    "title", "About LEUtil",
    "authors", (const char *[]){ "Yonder Dynamics: Astrobiology subteam", nullptr },
    nullptr
  );
}
