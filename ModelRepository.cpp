#include "ModelRepository.hpp"
#include <string>
#include "Spectrum.hpp"
#include "Program.hpp"

Spectrum &ModelRepository::createSpectrum(const std::string &nameHint)
{
  std::string name = nameHint;
  int i = 1;
  while (spectra.count(name))
  {
    name = nameHint + " (" + std::to_string(i++) + ")";
  }
  return spectra.emplace(name, name).first->second;
}

Program &ModelRepository::createProgram(const std::string &nameHint)
{
  std::string name = nameHint;
  int i = 1;
  while (programs.count(name))
  {
    name = nameHint + " (" + std::to_string(i++) + ")";
  }
  return programs.emplace(name, name).first->second;
}

Spectrum &ModelRepository::getSpectrum(const std::string &name)
{
  return spectra.at(name);
}

Program &ModelRepository::getProgram(const std::string &name)
{
  return programs.at(name);
}
