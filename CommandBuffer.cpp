#include "CommandBuffer.hpp"

#include <gtk/gtk.h>
#include <vector>
#include "Command.hpp"
#include "Vec2.hpp"
#include "ScaleOffset.hpp"

#define CMD_PUSH 1

CommandBuffer::CommandBuffer()
{ }

bool CommandBuffer::containsPoint(const Vec2 &pos) const
{
  return
    pos.x >= this->pos.x &&
    pos.x <= (this->pos.x + size.x) &&
    pos.y >= this->pos.y &&
    pos.y <= (this->pos.y + size.y);
}

// TODO class
bool CommandBuffer::includesRect(const Vec2 &pos, const Vec2 &size) const
{
  (void)pos;
  (void)size;
  return false;
}

void CommandBuffer::setSelected(int idx)
{
  if (idx == SELECT_WHOLE)
  {
    selected = true;
  }
  else
  {
    selectedCmds[idx] = true;
  }
}

void CommandBuffer::unselect()
{
  selectedCmds.assign(selectedCmds.size(), false);
  selected = false;
}

void CommandBuffer::draw(cairo_t *xr, const ScaleOffset &tfm) const
{
  (void)xr;
  (void)tfm;
}

void CommandBuffer::encode(std::vector<std::uint8_t> &buf) const
{
  buf.push_back(CMD_PUSH);
  for (const Command &cmd : cmds)
  {
    cmd.encode(buf);
  }
}

void CommandBuffer::recomputeSize()
{
}
