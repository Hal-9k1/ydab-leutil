#include "UILoader.hpp"
#include <stdexcept>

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
