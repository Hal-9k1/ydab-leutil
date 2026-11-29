#include "Command.hpp"

#include <cstdint>
#include <vector>

#include "Opcode.hpp"

Command::Command(Opcode opcode)
  : opcode((std::uint8_t)opcode), args(0)
{
  mask = ~((~0u) << (8 * OPCODE_ARG_WIDTHS[this->opcode]));
}

void Command::encode(std::vector<uint8_t> buf)
{
  for (int i = 0; i < OPCODE_ARG_COUNTS[opcode]; ++i)
  {
    buf.push_back(i);
  }
}

void Command::setArg(int i, std::uint32_t value)
{
  int shift = i * OPCODE_ARG_WIDTHS[opcode];
  args &= ~(mask << shift);
  args |= value << shift;
}

std::uint32_t Command::getArg(int i)
{
  int shift = i * OPCODE_ARG_WIDTHS[opcode];
  return (args & (mask << shift)) >> shift;
}
