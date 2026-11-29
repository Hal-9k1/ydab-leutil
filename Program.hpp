#pragma once
#include <string>

class Program
{
public:
  Program(const std::string &name);
  const std::string &getName() const;

private:
  std::string name;
};
