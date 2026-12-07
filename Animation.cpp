#include "Animation.hpp"
#include <gtk/gtk.h>
#include <cmath>

#define BASE 850

static float sigmoid(float k, float x)
{
  return 1.0f / (1.0f + std::powf(k, x));
}

Animation::Animation(GtkWidget *widget, float time, bool ease)
  : widget(widget), time(time), ease(ease), active(false)
{
  start();
  startFrameTime -= time * 1e6f + 1000;
  if (ease)
  {
    c = -sigmoid(BASE, 0.5f);
    k = 1.0f / (sigmoid(BASE, -0.5f) + c);
  }
}

void Animation::start()
{
  gtk_widget_queue_draw(widget);
  startFrameTime = gdk_frame_clock_get_frame_time(gtk_widget_get_frame_clock(widget));
  active = true;
}

bool Animation::isActive()
{
  return !active;
}

float Animation::getProgress()
{
  float t = getTime();
  if (t >= 1.0f)
  {
    t = 1.0f;
    active = false;
  }
  if (ease)
  {
    return (sigmoid(BASE, 0.5f - t) - c) * k;
  }
  else
  {
    return t;
  }
}

float Animation::getTime()
{
  guint64 curFrameTime = gdk_frame_clock_get_frame_time(gtk_widget_get_frame_clock(widget));
  return (curFrameTime - startFrameTime) * 1e-6f / time;
}
