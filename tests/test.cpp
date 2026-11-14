#include "test.h"
#include <iostream>
#include <stdexcept>

struct AssertFailed : public std::runtime_error
{
  AssertFailed(const std::string& msg)
  : std::runtime_error(msg.empty() ? "failed assertion" : msg)
  {
    // initializers only
  }
};

TestRegistry* TestRegistry::instance()
{
  static TestRegistry reg;
  return &reg;
}

TestSuite::TestSuite(const char* path, const char* name)
: path(path), name(name)
{
  TestRegistry::instance()->tests[path].push_back(this);
}

void TestSuite::assert(bool ok, const std::string& msg)
{
  if (!ok)
    throw AssertFailed(msg);
}

void TestSuite::expect(bool ok, const std::string& msg)
{
  if (!ok) {
    std::cerr << name << ": ";
    if (msg.empty())
      std::cerr << "failed expectation";
    else
      std::cerr << msg;
    std::cerr << std::endl;
    passed = false;
  }
}

int main(int argc, char** argv)
{
  for (auto [path, suites] : TestRegistry::instance()->tests) {
    std::string line2(path.size(), '=');
    std::string line1(path.size(), '-');
    std::cerr << line2 << std::endl << path << std::endl << line1 << std::endl;
    for (TestSuite* suite : suites) {
      std::cerr << "[TEST] " << suite->name << "\r" << std::flush;
      try {
        suite->run();
        if (suite->passed) {
          std::cerr << "[ OK ] " << suite->name << std::endl;
          continue;
        }
      } catch (std::exception& e) {
        std::cerr << suite->name << ": " << e.what() << std::endl;
      } catch (...) {
        std::cerr << suite->name << ": unknown exception" << std::endl;
      }
      std::cerr << "[FAIL] " << suite->name << std::endl;
    }
  }
  return 0;
}
