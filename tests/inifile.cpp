#include "test.h"
#include "inifile.h"
#include <sstream>
#include <vector>

class IniFileWarnLog : public IniFile
{
public:
  IniFileWarnLog() : IniFile("") {}

  std::vector<std::string> errors;
  bool parse(const std::string& content) {
    std::istringstream src(content);
    return IniFile::parse(src);
  }

protected:
  void reportError(const std::string& line) override {
    errors.push_back(line);
  }
};


TEST(IniFileParse)
{
  std::string content = R"(
a=b
[c]
d=e
[f]
g=1
i=2.3
# hash comment
; semicolon comment
)";
  IniFileWarnLog ini;
  expect(ini.parse(content));
  expect(ini.errors.empty());
  expect(ini["a"] == "b");
  expect(ini["c/d"] == "e");
  expect(ini["c"].empty());
  expect(ini["d"].empty());
  expect(ini.value<float>("f/i") == 2.3f);

  IniSection c = ini.section("c");
  expect(c["d"] == "e");
  expect(c["a"].empty());
  expect(c["c/d"].empty());

  bool found = false;
  for (const std::string& key : ini.keys()) {
    expect(!found);
    expect(key == "a");
    found = true;
  }

  bool foundG = false, foundI = false;
  for (const std::string& key : ini.section("f").keys()) {
    if (key == "g") {
      expect(!foundG);
      foundG = true;
    } else if (key == "i") {
      expect(!foundI);
      foundI = true;
    } else {
      expect(false);
    }
  }
  expect(foundG && foundI);
}

TEST(IniFileWarn)
{
  std::string content = R"(
no-eq
[no-close
)";
  IniFileWarnLog ini;
  expect(ini.parse(content));
  expect(std::find(ini.errors.begin(), ini.errors.end(), "no-eq") != ini.errors.end());
  expect(std::find(ini.errors.begin(), ini.errors.end(), "[no-close") != ini.errors.end());
}
