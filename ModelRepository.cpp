#include "ModelRepository.hpp"
#include <string>
#include "Spectrum.hpp"
#include "Program.hpp"

Spectrum &ModelRepository::createSpectrum(
  const std::string &nameHint,
  const std::string &experimentId,
  const std::string &programName
) {
  std::string nameBase = nameHint + "_" + experimentId;
  std::string name = nameHint; // Avoid using experiment id except in conflict
  if (spectra.count(name))
  {
    name = nameBase;
  }
  int i = 1;
  while (spectra.count(name))
  {
    name = nameBase + "_" + std::to_string(i++);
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

void ModelRepository::removeSpectrum(const std::string &name)
{
  spectra.erase(name);
}

void ModelRepository::removeProgram(const std::string &name)
{
  programs.erase(name);
}

void ModelRepository::clear()
{
  spectra.clear();
  programs.clear();
}
