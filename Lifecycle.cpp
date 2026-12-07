#include "Lifecycle.hpp"

#include <gtk/gtk.h>
#include <memory>
#include <fstream>
#include <string>
#include <optional>
#include <filesystem>
#include "MessageBox.hpp"
#include "ModelRepository.hpp"
#include "Navpane.hpp"
#include "Module.hpp"
#include "Workspace.hpp"
#include "UILoader.hpp"
#include "Program.hpp"
#include "Spectrum.hpp"
#include "res/main.css.min.hpp"
#include "res/main.ui.min.hpp"
#include "res/dialogs.ui.min.hpp"
#include "res/charge-symbolic.svg.min.hpp"
#include "res/list-symbolic.svg.min.hpp"

#define CREATE_ENTRY(name, methodName, value) \
  { name, callback<&Lifecycle::methodName>, nullptr, value, nullptr, {0}}
#define DIALOG_INTENT(isSave, type) \
  new DialogIntent { this, isSave, {}, {}, DialogIntent::type }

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
      pObj->filePath = path;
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
  GBytes *styleSrc = g_bytes_new_static(
    pResourceFile_res_main_css_min,
    resourceLength_res_main_css_min
  );
  GtkCssProvider *styleProvider = gtk_css_provider_new();
  gtk_css_provider_load_from_bytes(styleProvider, styleSrc);
  gtk_style_context_add_provider_for_display(
    gdk_display_get_default(),
    GTK_STYLE_PROVIDER(styleProvider),
    GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
  );
  g_bytes_unref(styleSrc);
  UILoader ui(pResourceFile_res_main_ui_min, resourceLength_res_main_ui_min);
  win = GTK_WINDOW(ui["window"]);
  gtk_window_set_application(win, app);
  gtk_menu_button_set_menu_model(GTK_MENU_BUTTON(ui["menuBtn"]), G_MENU_MODEL(ui["menu"]));
  pMsgBox = std::make_unique<MessageBox>(win);
  pModule = std::make_unique<Module>(win);
  GdkPaintable *programIcon = createResTexture(
    pResourceFile_res_list_symbolic_svg_min,
    resourceLength_res_list_symbolic_svg_min
  );
  GdkPaintable *spectrumIcon = createResTexture(
    pResourceFile_res_charge_symbolic_svg_min,
    resourceLength_res_charge_symbolic_svg_min
  );
  pNavpane = std::make_unique<Navpane>(ui, models, programIcon, spectrumIcon);
  pWorkspace = std::make_unique<Workspace>(
    ui,
    models,
    *pNavpane,
    programIcon,
    spectrumIcon,
    *pModule
  );
  pNavpane->setWorkspace(*pWorkspace);

  GActionMap *map = G_ACTION_MAP(app);
  static GActionEntry actions[]
  {
    CREATE_ENTRY("showNavpane", onToggleNavpane, "true"),
    CREATE_ENTRY("newProgram", onNewProgram, nullptr),
    CREATE_ENTRY("open", onOpenGeneric, nullptr),
    CREATE_ENTRY("openProgram", onOpenProgram, nullptr),
    CREATE_ENTRY("openSpectrum", onOpenSpectrum, nullptr),
    CREATE_ENTRY("closeAll", onCloseAll, nullptr),
    CREATE_ENTRY("unloadAll", onUnloadAll, nullptr),
    CREATE_ENTRY("unloadActive", onUnloadActive, nullptr),
    CREATE_ENTRY("deleteActive", onDeleteActive, nullptr),
    CREATE_ENTRY("saveActive", onSaveActive, nullptr),
    CREATE_ENTRY("specConfig", onSpecConfig, nullptr),
    CREATE_ENTRY("absConfig", onAbsConfig, nullptr),
    CREATE_ENTRY("help", onHelp, nullptr),
    CREATE_ENTRY("about", onAbout, nullptr)
  };
  g_action_map_add_action_entries(map, actions, G_N_ELEMENTS(actions), this);
  pNavpane->bindNotEmpty(G_OBJECT(g_action_map_lookup_action(map, "closeAll")), "enabled");
  pNavpane->bindNotEmpty(G_OBJECT(g_action_map_lookup_action(map, "unloadActive")), "enabled");
  pNavpane->bindNotEmpty(G_OBJECT(g_action_map_lookup_action(map, "deleteActive")), "enabled");
  pNavpane->bindNotEmpty(G_OBJECT(g_action_map_lookup_action(map, "saveActive")), "enabled");

  UILoader dialogs(pResourceFile_res_dialogs_ui_min, resourceLength_res_dialogs_ui_min);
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
    DIALOG_INTENT(false, ANY)
  );
}

void Lifecycle::onOpenProgram()
{
  gtk_file_dialog_open(
    chooseProgramDialog,
    win,
    nullptr,
    dialogCallback,
    DIALOG_INTENT(false, PROGRAM)
  );
}

void Lifecycle::onOpenSpectrum()
{
  gtk_file_dialog_open(
    chooseSpectrumDialog,
    win,
    nullptr,
    dialogCallback,
    DIALOG_INTENT(false, SPECTRUM)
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
        pMsgBox->pushMessage(
          "Failed to save program: program is no longer selected" MSGBOX_REPORT
        );
        return;
      }
      if (!models.programExists(*programName))
      {
        pMsgBox->pushMessage("Failed to save program: program is not loaded" MSGBOX_REPORT);
        return;
      }
      models.getProgram(*programName).saveTo(intent.file, intent.filePath);
      pWorkspace->updateProgramFilePath();
    }
    else
    {
      std::optional<std::string> specName = pWorkspace->getActiveSpectrumName();
      if (!specName)
      {
        pMsgBox->pushMessage(
          "Failed to save spectrum: spectrum is no longer selected" MSGBOX_REPORT
        );
        return;
      }
      models.getSpectrum(*specName).saveTo(intent.file, intent.filePath);
      pWorkspace->updateSpectrumFilePath();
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
      program.loadFromFileBody(intent.file, intent.filePath);
      pNavpane->addProgram(program.getName());
      pNavpane->selectProgram(program.getName());
      pWorkspace->updateProgramFilePath();
    }
    else
    {
      std::string programName;
      std::string experimentId;
      std::string name;
      SpectrumCsvType type;
      bool success = getSpectrumDetails(intent.file, programName, experimentId, name, type);
      if (!success)
      {
        pMsgBox->pushMessage("Failed to parse spectrum file");
        return;
      }
      Spectrum &spectrum = models.createSpectrum(name, experimentId, programName);
      spectrum.loadFromFileBody(intent.file, intent.filePath, type);
      pNavpane->addSpectrum(spectrum);
      pWorkspace->updateProgramFilePath();
    }
  }
}

void Lifecycle::onCloseAll()
{
  pWorkspace->closeAll();
}

void Lifecycle::onUnloadAll()
{
  pWorkspace->closeAll();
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
  bool isProgram = true;
  std::optional<std::string> name = pWorkspace->getActiveProgramName();
  std::optional<std::string> path;
  if (name)
  {
    if (!models.programExists(*name))
    {
      pMsgBox->pushMessage("Failed to delete file: program is a ghost" MSGBOX_REPORT);
      return;
    }
    path = models.getProgram(*name).getFilePath();
  }
  else
  {
    isProgram = false;
    name = pWorkspace->getActiveSpectrumName();
    if (!name)
    {
      pMsgBox->pushMessage("Failed to delete file: nothing selected" MSGBOX_REPORT);
      return;
    }
    path = models.getSpectrum(*name).getFilePath();
  }
  if (!path)
  {
    pMsgBox->pushMessage("Failed to delete file: object does not have path" MSGBOX_REPORT);
    return;
  }
  if (!std::filesystem::remove(*path))
  {
    pMsgBox->pushMessage("Failed to delete file: path does not exist");
  }
  if (isProgram)
  {
    models.getProgram(*name).clearPath();
    pWorkspace->updateProgramFilePath();
  }
  else
  {
    models.getSpectrum(*name).clearPath();
    pWorkspace->updateSpectrumFilePath();
  }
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
      DIALOG_INTENT(true, PROGRAM)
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
      DIALOG_INTENT(true, SPECTRUM)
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
