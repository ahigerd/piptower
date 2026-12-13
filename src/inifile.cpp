#include "inifile.h"
#include <algorithm>
#include <fstream>
#include <iostream>

IniSection::IniSection(IniFile* ini, const std::string& prefix)
: ini(ini), prefix(prefix)
{
  // initializers only
}

IniSection IniSection::section(const std::string& name) const
{
  return IniSection(ini, prefix + name + "/");
}

std::string IniSection::value(const std::string& key) const
{
  auto iter = ini->values.find(prefix + key);
  if (iter == ini->values.end())
    return std::string();
  return iter->second;
}

std::vector<std::string> IniSection::sections() const
{
  std::vector<std::string> result;
  std::size_t prefixLen = prefix.size();
  for (auto [k, _] : ini->values) {
    if (!k.starts_with(prefix))
      continue;
    int slash = k.find('/', prefixLen);
    if (slash == std::string::npos)
      continue;
    std::string section = k.substr(prefixLen, slash - prefixLen);
    if (std::find(result.begin(), result.end(), section) == result.end())
      result.push_back(section);
  }
  return result;
}

IniFile::IniFile(const std::string& path)
: IniSection(this, "")
{
  if (path.empty())
    return;
  std::ifstream src(path);
  if (!parse(src))
    std::cerr << "[WARN] Unable to read " << path << std::endl;
}

IniFile::IniFile(std::istream& src)
: IniSection(this, "")
{
  if (!parse(src))
    std::cerr << "[WARN] Unable to read ini input stream" << std::endl;
}

void IniFile::reportError(const std::string& line)
{
  std::cerr << "[WARN] Invalid ini line: " << line << std::endl;
}

static std::string stripWhitespace(const std::string& str)
{
  int start = str.find_first_not_of(" \t");
  if (start == std::string::npos)
    return {};
  int end = str.find_last_not_of(" \t\r\n");
  if (end == std::string::npos)
    return str.substr(start);
  return str.substr(start, end + 1 - start);
}

bool IniFile::parse(std::istream& src)
{
  if (!src) {
    return false;
  }
  std::string line;
  std::string section;
  while (src) {
    std::getline(src, line);
    line = stripWhitespace(line);
    if (line.empty() || line[0] == '#' || line[0] == ';')
      continue;
    if (line[0] == '[') {
      if (line.back() == ']') {
        section = line.substr(1, line.size() - 2) + "/";
      } else {
        reportError(line);
      }
      continue;
    }
    auto eqPos = line.find('=');
    if (eqPos == std::string::npos) {
      reportError(line);
      continue;
    }
    std::string key = stripWhitespace(line.substr(0, eqPos));
    values[section + key] = stripWhitespace(line.substr(eqPos + 1));
  }
  return true;
}
