#include "Opcode.hpp"

int OPCODE_ARG_COUNTS[]
{
  0, // spacer
  1, // SIEVE
  1, // DARK_CUVETTE
  1, // LASER_CUVETTE
  1, // LED_CUVETTE
  0, // OPTICS_OFF
  2, // ADD_SOIL
  0, // DISCARD_SOIL
  1, // STIR
  1, // SLEEP
  0, // AWAIT
  1  // SIGNAL
};

int OPCODE_ARG_WIDTHS[]
{
  0, // spacer
  1, // SIEVE
  1, // DARK_CUVETTE
  1, // LASER_CUVETTE
  1, // LED_CUVETTE
  0, // OPTICS_OFF
  1, // ADD_SOIL
  0, // DISCARD_SOIL
  4, // STIR
  4, // SLEEP
  0, // AWAIT
  1  // SIGNAL
};
