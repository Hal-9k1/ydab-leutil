#include "Program.hpp"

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

std::vector<std::uint8_t> Program::encode()
{
  std::vector<std::uint8_t> byteBuf;
  for (const CommandBuffer &buf : bufs)
  {
    buf.encode(byteBuf);
  }
  return byteBuf;
}

void Program::draw(cairo_t *xr, const ScaleOffset &tfm) const
{
  for (const CommandBuffer &buf : bufs)
  {
    buf.draw(xr, tfm);
  }
}

std::string readProgramFileHeader(std::istream &stream)
{
  auto pos = stream.tellg();
  std::string magic(MAGIC.size(), '\0');
  stream.read(magic.data(), MAGIC.size());
  if (magic != MAGIC)
  {
    stream.seekg(pos);
    return "";
  }
  pos = stream.tellg();
  stream.ignore(-1, '\x00');
  auto len = stream.tellg() - pos - 1;
  stream.seekg(pos);
  std::string name(len, '\x00');
  stream.read(name.data(), len);
  return name;
}
