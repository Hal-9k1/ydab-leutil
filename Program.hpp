#pragma once
#include <string>
#include <istream>

class Program
{
public:
  Program(const std::string &name);
  const std::string &getName() const;
  void loadFromFileBody(std::istream &stream);
  void saveTo(std::ostream &stream);

private:
  std::string name;
};

std::string readProgramFileHeader(std::istream &stream);
