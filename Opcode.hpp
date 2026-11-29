#pragma once
#include <cstdint>

enum class Opcode : std::uint8_t
{
  SIEVE = 1, // 1
  DARK_CUVETTE, // 1
  LASER_CUVETTE, // 1
  LED_CUVETTE, // 1
  OPTICS_OFF, // 0
  ADD_SOIL, // 2
  DISCARD_SOIL, // 0
  STIR, // 4
  SLEEP, // 4
  AWAIT, // 0
  SIGNAL // 1
};

extern int OPCODE_ARG_COUNTS[];
// Requires all arguments per opcode to have same width:
extern int OPCODE_ARG_WIDTHS[];
