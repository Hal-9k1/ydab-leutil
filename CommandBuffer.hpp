#pragma once
#include <gtk/gtk.h>
#include <vector>
#include "Command.hpp"
#include "Vec2.hpp"

class ScaleOffset;

class CommandBuffer
{
public:
  static constexpr int SELECT_WHOLE = -1;
  Vec2 pos;

  CommandBuffer();
  bool containsPoint(const Vec2 &pos) const;
  bool includesRect(const Vec2 &pos, const Vec2 &size) const;
  void setSelected(int idx);
  void unselect();
  void draw(cairo_t *xr, const ScaleOffset &tfm) const;
  void encode(std::vector<std::uint8_t> &buf) const;

private:
  std::vector<Command> cmds;
  Vec2 size;
  bool selected;
  std::vector<bool> selectedCmds;

  void recomputeSize();
};
