#include "Program.hpp"

#include <limits>
#include <string>
#include <istream>

static std::string MAGIC("YDAB_PF\x01");

Program::Program(const std::string &name)
  : name(name)
{ }

const std::string &Program::getName() const
{
  return name;
}

const std::optional<std::string> &Program::getFilePath() const
{
  return filePath;
}

void Program::loadFromFileBody(std::istream &stream, const std::string &path)
{
  (void)stream;
  filePath = path;
}

void Program::saveTo(std::ostream &, const std::string &path)
{
  filePath = path;
}

void Program::clearPath()
{
  filePath.reset();
}

std::string readProgramFileHeader(std::istream &stream)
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
