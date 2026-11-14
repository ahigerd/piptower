#ifndef PIP_TEST_H
#define PIP_TEST_H

#include <map>
#include <string>
#include <vector>

struct TestSuite
{
  TestSuite(const char* path, const char* name);

  const char* const path;
  const char* const name;
  bool passed = true;

  virtual void run() = 0;

  void assert(bool ok, const std::string& msg = std::string());
  void expect(bool ok, const std::string& msg = std::string());
};

struct TestRegistry
{
  static TestRegistry* instance();

  std::map<std::string, std::vector<TestSuite*>> tests;
};

#define TEST(NAME) struct NAME : public TestSuite { NAME() : TestSuite(__FILE__, #NAME) {} void run() override; } reg_ ## NAME; void NAME::run()

#endif
