#pragma once
#include <gtk/gtk.h>
#include <string>
#include <deque>

class MessageBox
{
public:
  MessageBox(GtkWindow *parentWin);
  void pushMessage(const std::string &msg);

private:
  GtkWindow *parentWin;
  std::deque<std::string> msgs;
  GtkWindow *box;
  GtkLabel *label;
  GtkButton *next;
  GtkButton *dismiss;

  void open();
  void onNext();
  void onDismiss();
  void update();
};

#define MSGBOX_REPORT "?!\n\nThis should not have happened. Please report this error."
