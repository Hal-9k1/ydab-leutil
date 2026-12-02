#pragma once
#include <gtk/gtk.h>
#include <string>

class UILoader
{
public:
  UILoader(const char *src, unsigned int len);
  ~UILoader();
  GObject *operator[](const char *name) const;

private:
  GtkBuilder *builder;
};

GdkPaintable *createResTexture(const char *src, unsigned int len);
void buttonAddResImage(GtkButton *btn, const char *src, unsigned int len);
void setAbridgedLabel(GtkLabel *label, std::string text);
