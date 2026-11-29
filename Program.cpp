#include "Program.hpp"

#include <string>

Program::Program(const std::string &name)
  : name(name)
{ }

const std::string &Program::getName() const
{
  return name;
}
