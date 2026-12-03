#pragma once
#include <string>
#include <optional>
#include <istream>
#include <ostream>
#include <vector>

enum SpectrumCsvType
{
  CSV_TYPE_YDAB,
  CSV_TYPE_STUDIO,
  CSV_TYPE_SPECTRAGRYPH,
  CSV_TYPE_PLAIN
};

class Spectrum
{
public:
  Spectrum(const std::string &name, const std::string &experimentId, const std::string &programName);
  const std::string &getName() const;
  const std::string &getExperimentId() const;
  const std::string &getProgramName() const;
  const std::optional<std::string> &getFilePath() const;
  void saveTo(std::ostream &stream, const std::string &path);
  void loadFromFileBody(std::istream &stream, const std::string &path, SpectrumCsvType type);
  void clearPath();

private:
  std::string name;
  std::string experimentId;
  std::string programName;
  std::optional<std::string> filePath;
  std::vector<float> x;
  std::vector<float> y;
};

std::string createExperimentId();
bool getSpectrumDetails(
  std::istream &stream,
  std::string &outProgramName,
  std::string &outExperimentId,
  std::string &outName,
  SpectrumCsvType &outType
);
