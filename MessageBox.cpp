#include "MessageBox.hpp"

#include <gtk/gtk.h>
#include <string>
#include "UILoader.hpp"
#include "res/msgbox.ui.xmlmin.hpp"

MessageBox::MessageBox(GtkWindow *parentWin)
  : parentWin(parentWin), box(nullptr)
{ }

void MessageBox::open()
{
  UILoader loader(pResourceFile_res_msgbox_ui_xmlmin, resourceLength_res_msgbox_ui_xmlmin);
  box = GTK_WINDOW(loader["msgbox"]);
  gtk_window_set_transient_for(box, parentWin);
  label = GTK_LABEL(loader["msg"]);
  next = GTK_BUTTON(loader["next"]);
  dismiss = GTK_BUTTON(loader["dismiss"]);
  g_signal_connect(
    G_OBJECT(next),
    "clicked",
    G_CALLBACK(+[](GtkButton *, gpointer userdata)
    {
      static_cast<MessageBox *>(userdata)->onNext();
    }),
    this
  );
  g_signal_connect(
    G_OBJECT(dismiss),
    "clicked",
    G_CALLBACK(+[](GtkButton *, gpointer userdata)
    {
      static_cast<MessageBox *>(userdata)->onDismiss();
    }),
    this
  );
  g_signal_connect(
    G_OBJECT(box),
    "close-request",
    G_CALLBACK(+[](GtkButton *, gpointer userdata)
    {
      static_cast<MessageBox *>(userdata)->onDismiss();
    }),
    this
  );
  gtk_window_present(box);
}

void MessageBox::pushMessage(const std::string &msg)
{
  msgs.push_back(msg);
  update();
}

void MessageBox::onNext()
{
  msgs.pop_front();
  update();
}

void MessageBox::onDismiss()
{
  msgs.clear();
  update();
}

void MessageBox::update()
{
  if (msgs.empty())
  {
    gtk_window_destroy(box);
    box = nullptr;
  }
  else
  {
    if (box == nullptr)
    {
      open();
    }
    gtk_label_set_label(label, msgs.front().c_str());
    std::string dismissLabel = "Dismiss all (" + std::to_string(msgs.size() - 1) + " more)";
    gtk_button_set_label(dismiss, dismissLabel.c_str());
    gtk_widget_set_sensitive(GTK_WIDGET(dismiss), (bool)msgs.size());
  }
}
