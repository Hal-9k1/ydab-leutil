#include "UILoader.hpp"
#include <stdexcept>
#include <string>

UILoader::UILoader(const char *src, unsigned int len)
{
  builder = gtk_builder_new();
  gtk_builder_add_from_string(builder, src, len, nullptr);
}

UILoader::~UILoader()
{
  g_object_unref(builder);
}

GObject *UILoader::operator[](const char *name) const
{
  GObject *obj = gtk_builder_get_object(builder, name);
  if (!obj)
  {
    throw std::logic_error("UILoader: id does not exist");
  }
  return obj;
}

GdkPaintable *createResTexture(const char *src, unsigned int len)
{
  GBytes *bytes = g_bytes_new_static(src, len);
  GdkPaintable *tex = GDK_PAINTABLE(gdk_texture_new_from_bytes(bytes, nullptr));
  g_bytes_unref(bytes);
  return tex;
}

void buttonAddResImage(GtkButton *btn, const char *src, unsigned int len)
{
  GdkPaintable *tex = createResTexture(src, len);
  GtkWidget *image = gtk_image_new_from_paintable(tex);
  g_object_unref(tex);
  gtk_button_set_child(btn, image);
  gtk_widget_add_css_class(GTK_WIDGET(btn), "image-button"); // replicate behavior of icon-name prop
}

void setAbridgedLabel(GtkLabel *label, std::string text)
{
  gtk_widget_set_tooltip_text(GTK_WIDGET(label), text.c_str());
  if (text.size() < 24)
  {
    text += std::string(24 - text.size(), ' ');
  }
  else if (text.size() > 24)
  {
    text = text.substr(0, 10) + "..." + text.substr(text.size() - 11, 11);
  }
  gtk_label_set_label(label, text.c_str());
}
