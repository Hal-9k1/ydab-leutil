#include "Lifecycle.hpp"

#include <gtk/gtk.h>
#include <memory>
#include <fstream>
#include <string>
#include "UILoader.hpp"
#include "Navpane.hpp"
#include "Workspace.hpp"
#include "ModelRepository.hpp"
#include "Spectrometer.hpp"
#include "res/main.ui.hpp"
#include "res/dialogs.ui.hpp"
#include "Program.hpp"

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

void Lifecycle::init()
{
  UILoader ui(pResourceFile_res_main_ui, resourceLength_res_main_ui);
  win = GTK_WINDOW(ui["window"]);
  gtk_window_set_application(win, app);
  gtk_menu_button_set_menu_model(GTK_MENU_BUTTON(ui["menuBtn"]), G_MENU_MODEL(ui["menu"]));
  pNavpane = std::make_unique<Navpane>(ui, models);
  pWorkspace = std::make_unique<Workspace>(ui, models, *pNavpane, spectrometer);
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
  //pNavpane->addProgram(models.createProgram("foobar").getName());
  //pNavpane->addProgram(models.createProgram("bazber").getName());
  //pNavpane->addProgram(models.createProgram("bordon").getName());
  //pNavpane->addProgram(models.createProgram("ganerp").getName());
  pNavpane->addProgram("foobar");
  pNavpane->addProgram("bazber");
  pNavpane->addProgram("bordon");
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
}

void Lifecycle::onToggleNavpane()
{
  pNavpane->toggle();
}

void Lifecycle::onNewProgram()
{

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
  if (intent.isSave)
  {
    // TODO
  }
  else if (intent.file.is_open())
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
          // expected a program but failed to read header... TODO tell user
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
      //Spectrum &spectrum = models.createSpectrum();
      //pNavpane->addSpectrum(spectrum);
    }
  }
}
// TODO: all those down there
void Lifecycle::onCloseAll()
{

}

void Lifecycle::onUnloadActive()
{

}

void Lifecycle::onDeleteActive()
{

}

void Lifecycle::onSaveActive()
{

}

void Lifecycle::onSpecConfig()
{

}

void Lifecycle::onAbsConfig()
{

}

void Lifecycle::onHelp()
{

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
