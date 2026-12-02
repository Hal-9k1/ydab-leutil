#pragma once
#include <string>
#include <optional>
#include <istream>

class Program
{
public:
  Program(const std::string &name);
  const std::string &getName() const;
  const std::optional<std::string> &getFilePath() const;
  void loadFromFileBody(std::istream &stream, const std::string &path);
  void saveTo(std::ostream &stream, const std::string &path);
  void clearPath();

private:
  std::string name;
  std::optional<std::string> filePath;
};

std::string readProgramFileHeader(std::istream &stream);
