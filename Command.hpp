#pragma once
#include <cstdint>
#include <vector>
#include "Opcode.hpp"

class Command
{
public:
  const std::uint8_t opcode;

  Command(Opcode opcode);
  void encode(std::vector<std::uint8_t> &buf) const;
  void setArg(int i, std::uint32_t value);
  std::uint32_t getArg(int i) const;

private:
  std::uint32_t args;
  std::uint32_t mask;
};
