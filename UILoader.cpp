#include "UILoader.hpp"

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
  return gtk_builder_get_object(builder, name);
}
