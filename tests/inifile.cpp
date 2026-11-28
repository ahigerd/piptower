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

static std::string testContent = R"(
a=b
[c]
d=e
[f]
g=1
i=2.3
h/j=4
# hash comment
; semicolon comment
)";

TEST(IniFileParse)
{
  IniFileWarnLog ini;
  assert(ini.parse(testContent));
  assert(ini.errors.empty());

  expect(ini["a"] == "b");
  expect(ini["c/d"] == "e");
  expect(ini["c"].empty());
  expect(ini["d"].empty());
  expect(ini.value<float>("f/i") == 2.3f);

  IniSection c = ini.section("c");
  expect(c["d"] == "e");
  expect(c["a"].empty());
  expect(c["c/d"].empty());
}

TEST(IniFileKeys)
{
  IniFileWarnLog ini;
  assert(ini.parse(testContent));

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

TEST(IniFileSections)
{
  IniFileWarnLog ini;
  assert(ini.parse(testContent));

  bool foundC = false, foundF = false;
  for (const std::string& name : ini.sections()) {
    if (name == "c") {
      expect(!foundC);
      foundC = true;
    } else if (name == "f") {
      expect(!foundF);
      foundF = true;
    } else {
      expect(false);
    }
  }
  expect(foundC && foundF);

  bool foundH = false;
  for (const std::string& name : ini.section("f").sections()) {
    expect(!foundH);
    expect(name == "h");
    foundH = true;
  }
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
