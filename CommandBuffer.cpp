#include "CommandBuffer.hpp"

#include <gtk/gtk.h>
#include <vector>
#include "Command.hpp"
#include "Vec2.hpp"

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
  (void)idx;
}

void CommandBuffer::unselect()
{
}

void CommandBuffer::draw(cairo_t *xr, float xScale, float yScale) const
{
  (void)xr;
  (void)xScale;
  (void)yScale;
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
