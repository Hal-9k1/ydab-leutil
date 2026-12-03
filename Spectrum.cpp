#include "Spectrum.hpp"

#include <chrono>
#include <ctime>
#include <string>
#include <istream>
#include <ostream>
#include <vector>

#define YDAB_CSV_MAGIC "Yonder Dynamics Astrobiology: spectrum CSV file"
#define NO_FIELD_EXPECTATION -1

static bool readCsvLine(std::istream &stream, std::vector<std::string> &out, int expect)
{
  out.clear();
  std::string buf;
  bool inQuote = false;
  bool sawQuote = false;
  char c;
  while (true)
  {
    stream.get(c);
    if (stream.fail())
    {
      return false;
    }
    if (stream.eof())
    {
      out.push_back(buf);
      return (expect == NO_FIELD_EXPECTATION || (int)out.size() == expect) && !inQuote;
    }
    if (c == '"')
    {
      if (inQuote)
      {
        if (sawQuote)
        {
          buf += c;
          sawQuote = false;
        }
        else
        {
          sawQuote = true;
        }
      }
      else
      {
        inQuote = true;
      }
    }
    else
    {
      sawQuote = false;
      if (!inQuote)
      {
        if (c == ',' || c == '\n')
        {
          out.push_back(buf);
          buf.clear();
        }
        if (c == '\n')
        {
          return expect == NO_FIELD_EXPECTATION || (int)out.size() == expect;
        }
        if (expect != NO_FIELD_EXPECTATION && (int)out.size() == expect)
        {
          return false;
        }
      }
      buf += c;
    }
  }
}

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

void Spectrum::loadFromFileBody(std::istream &stream, const std::string &path, SpectrumCsvType type)
{
  filePath = path;
  if (type == CSV_TYPE_YDAB || type == CSV_TYPE_PLAIN)
  {
    std::vector<std::string> line;
    while (readCsvLine(stream, line, 2))
    {
      float x0;
      float y0;
      try
      {
        x0 = std::stof(line[0]);
        y0 = std::stof(line[1]);
      }
      catch (std::logic_error &)
      {
        return;
      }
      x.push_back(x0);
      y.push_back(y0);
    }
  }
  else if (type == CSV_TYPE_STUDIO)
  {
    std::vector<std::string> line;
    while (readCsvLine(stream, line, 4))
    {
      float x0;
      float y0;
      try
      {
        x0 = std::stof(line[1]);
        y0 = std::stof(line[3]);
      }
      catch (std::logic_error &)
      {
        return;
      }
      x.push_back(x0);
      y.push_back(y0);
    }
  }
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
  std::string &outName,
  SpectrumCsvType &outType
) {
  auto pos = stream.tellg();
  std::vector<std::string> line;
  if (!readCsvLine(stream, line, NO_FIELD_EXPECTATION))
  {
    return false;
  }
  if (line.size() == 1 && line[0] == YDAB_CSV_MAGIC && readCsvLine(stream, line, 3))
  {
    outProgramName = line[0];
    outExperimentId = line[1];
    outName = line[2];
    outType = CSV_TYPE_YDAB;
    return true;
  }
  if (line.size() == 2 && line[0] == "Scan Date:")
  {
    outName = line[1];
    if (!readCsvLine(stream, line, 2) || line[0] != "Integration Time:")
    {
      return false;
    }
    outProgramName = std::string("itg") + line[1] + "_avgs";
    if (!readCsvLine(stream, line, 2) || line[0] != "Number of Averages:")
    {
      return false;
    }
    outProgramName += line[1];
    if (!readCsvLine(stream, line, 0) || !readCsvLine(stream, line, 4))
    {
      return false;
    }
    outExperimentId = "unknown";
    outType = CSV_TYPE_STUDIO;
    return true;
  }
  if (line.size() == 2)
  {
    bool matches = true;
    try
    {
      std::stof(line[0]);
      std::stof(line[1]);
    }
    catch (std::logic_error &)
    {
      matches = false;
    }
    if (matches)
    {
      outProgramName = "unknown";
      outExperimentId = "unknown";
      outName = "Plain CSV import";
      outType = CSV_TYPE_PLAIN;
      stream.seekg(pos);
      return true;
    }
  }
  return false;
}
