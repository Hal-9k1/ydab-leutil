#include "Program.hpp"

#include <limits>
#include <string>

static std::string MAGIC("YDAB_PF\x01");

Program::Program(const std::string &name)
  : name(name)
{ }

const std::string &Program::getName() const
{
  return name;
}

void Program::loadFromFileBody(std::fstream &stream)
{
  (void)stream;
  // TODO
}

std::string readProgramFileHeader(std::fstream &stream)
{
  auto max = std::numeric_limits<std::streamsize>::max();
  auto pos = stream.tellg();
  std::string magic(MAGIC.size(), '\0');
  stream.read(magic.data(), MAGIC.size());
  if (magic != MAGIC)
  {
    stream.seekg(pos);
    return "";
  }
  pos = stream.tellg();
  stream.ignore(max, '\x00');
  auto len = stream.tellg() - pos - 1;
  stream.seekg(pos);
  std::string name(len, '\x00');
  stream.read(name.data(), len);
  return name;
}
