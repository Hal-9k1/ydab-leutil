#pragma once
#include <gtk/gtk.h>

class UILoader
{
public:
  UILoader(const char *src, unsigned int len);
  ~UILoader();
  GObject *operator[](const char *name) const;

private:
  GtkBuilder *builder;
};

void buttonAddResImage(GtkButton *btn, const char *src, unsigned int len);
