#pragma once
#include <string>

class Spectrum
{
public:
  Spectrum(const std::string &name, const std::string &experimentId, const std::string &programName);
  const std::string &getName() const;
  const std::string &getExperimentId() const;
  const std::string &getProgramName() const;

private:
  std::string name;
  std::string experimentId;
  std::string programName;
};

std::string createExperimentId();
