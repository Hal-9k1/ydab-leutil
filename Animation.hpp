#pragma once
#include <gtk/gtk.h>

class Animation
{
public:
  Animation(GtkWidget *widget, float time, bool ease);
  void start();
  bool isActive();
  float getProgress();

private:
  GtkWidget *widget;
  float time;
  bool ease;
  bool active;
  gint64 startFrameTime;
  float c;
  float k;

  float getTime();
};
