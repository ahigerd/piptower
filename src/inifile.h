#ifndef PIP_INIFILE_H
#define PIP_INIFILE_H

#include <map>
#include <ranges>
#include <sstream>
#include <string>
#include <vector>

class IniFile;

class IniSection
{
public:
  IniSection(IniFile* ini, const std::string& prefix);
  IniSection(const IniSection&) = default;
  IniSection(IniSection&&) = default;

  IniSection section(const std::string& name) const;

  std::string value(const std::string& key) const;

  template <typename T>
  T value(const std::string& key) const
  {
    std::istringstream ss(value(key));
    T result = T();
    ss >> result;
    return result;
  }

  inline std::string operator[](const std::string& key) const { return value(key); }

  inline auto keys() const;
  std::vector<std::string> sections() const;

private:
  IniFile* ini;
  std::string prefix;
};

class IniFile : public IniSection
{
  friend class IniSection;
public:
  IniFile(const std::string& path);
  IniFile(std::istream& stream);

protected:
  virtual void reportError(const std::string& line);
  bool parse(std::istream& src);

private:
  std::map<std::string, std::string> values;
};

auto IniSection::keys() const {
  return ini->values | std::views::keys |
    std::views::filter([this](const std::string& key) { return key.starts_with(prefix) && key.find("/", prefix.size()) == std::string::npos; }) |
    std::views::transform([this](const std::string& key) {
      std::string k = key.substr(prefix.size());
      std::size_t slash = key.rfind("/");
      return key.substr(slash + 1);
    });
}

#endif
