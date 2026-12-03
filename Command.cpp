#include "Command.hpp"

#include <cstdint>
#include <vector>

#include "Opcode.hpp"

Command::Command(Opcode opcode)
  : opcode((std::uint8_t)opcode), args(0)
{
  mask = ~((~0u) << (8 * OPCODE_ARG_WIDTHS[this->opcode]));
}

void Command::encode(std::vector<uint8_t> &buf) const
{
  for (int i = 0; i < OPCODE_ARG_COUNTS[opcode]; ++i)
  {
    std::uint32_t padded = getArg(i);
    for (int byte = OPCODE_ARG_WIDTHS[opcode]; byte >= 0; --byte)
    {
      buf.push_back((padded >> (byte * 8)) & 0xff);
    }
  }
}

void Command::setArg(int i, std::uint32_t value)
{
  int shift = i * OPCODE_ARG_WIDTHS[opcode];
  args &= ~(mask << shift);
  args |= value << shift;
}

std::uint32_t Command::getArg(int i) const
{
  int shift = i * OPCODE_ARG_WIDTHS[opcode];
  return (args & (mask << shift)) >> shift;
}
