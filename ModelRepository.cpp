#include "ModelRepository.hpp"
#include <string>
#include "Spectrum.hpp"
#include "Program.hpp"

Spectrum &ModelRepository::createSpectrum(
  const std::string &nameHint,
  const std::string &experimentId,
  const std::string &programName
) {
  std::string name = nameHint;
  int i = 1;
  while (spectra.count(name))
  {
    name = nameHint + " (" + std::to_string(i++) + ")";
  }
  return spectra.emplace(
    std::piecewise_construct,
    std::forward_as_tuple(name),
    std::forward_as_tuple(name, experimentId, programName)
  ).first->second;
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

bool ModelRepository::programExists(const std::string &name) const
{
  return programs.count(name);
}
