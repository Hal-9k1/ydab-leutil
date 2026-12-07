#pragma once
#include <cstdint>
#include <istream>
#include <optional>
#include <string>
#include <vector>
#include "CommandBuffer.hpp"

class Program
{
public:
  Program(const std::string &name);
  const std::string &getName() const;
  const std::optional<std::string> &getFilePath() const;
  void loadFromFileBody(std::istream &stream, const std::string &path);
  void saveTo(std::ostream &stream, const std::string &path);
  void clearPath();
  std::vector<std::uint8_t> encode();
  void draw(cairo_t *xr, const ScaleOffset &tfm) const;

private:
  std::string name;
  std::optional<std::string> filePath;
  std::vector<CommandBuffer> bufs;
};

std::string readProgramFileHeader(std::istream &stream);
