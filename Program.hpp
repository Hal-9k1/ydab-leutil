#pragma once
#include <string>
#include <fstream>

class Program
{
public:
  Program(const std::string &name);
  const std::string &getName() const;
  void loadFromFileBody(std::fstream &stream);

private:
  std::string name;
};

std::string readProgramFileHeader(std::fstream &stream);
