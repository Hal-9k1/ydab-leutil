#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include "Spectrum.hpp"
#include "Program.hpp"

class ModelRepository
{
public:
  Spectrum &createSpectrum(
    const std::string &nameHint,
    const std::string &experimentId,
    const std::string &programName
  );
  Program &createProgram(const std::string &nameHint);
  Spectrum &getSpectrum(const std::string &name);
  Program &getProgram(const std::string &name);
  bool programExists(const std::string &name) const;
  void removeSpectrum(const std::string &name);
  void removeProgram(const std::string &name);
  void clear();

private:
  std::unordered_map<std::string, Spectrum> spectra;
  std::unordered_map<std::string, Program> programs;
};
