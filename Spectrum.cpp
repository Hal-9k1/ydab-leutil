#include "Spectrum.hpp"

#include <chrono>
#include <ctime>
#include <string>
#include <istream>
#include <ostream>

Spectrum::Spectrum(
  const std::string &name,
  const std::string &experimentId,
  const std::string &programName
) : name(name), experimentId(experimentId), programName(programName)
{ }

const std::string &Spectrum::getName() const
{
  return name;
}

const std::string &Spectrum::getExperimentId() const
{
  return experimentId;
}

const std::string &Spectrum::getProgramName() const
{
  return programName;
}

const std::optional<std::string> &Spectrum::getFilePath() const
{
  return filePath;
}

void Spectrum::saveTo(std::ostream &, const std::string &path)
{
  filePath = path;
}

void Spectrum::loadFromFileBody(std::istream &, const std::string &path)
{
  filePath = path;
}

void Spectrum::clearPath()
{
  filePath.reset();
}

std::string createExperimentId()
{
  std::time_t tt = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
  std::tm tp = *std::localtime(&tt);
  char out[25];
  std::strftime(out, 25, "%c", &tp);
  return out;
}

bool getSpectrumDetails(
  std::istream &stream,
  std::string &outProgramName,
  std::string &outExperimentId,
  std::string &outName
) {
  (void)stream;
  (void)outProgramName;
  (void)outExperimentId;
  (void)outName;
  return false; // TODO
}
