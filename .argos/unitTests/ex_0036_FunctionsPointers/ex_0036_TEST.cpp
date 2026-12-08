extern "C"
{
  #include "../../../Exercises/ex_0036_FunctionsPointers/ex_0036_FunctionsPointers.h"
}

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "Common/Utils.h"

static double half(double x)
{
  return x / 2.0;
}

static double add_one(double x)
{
  return x + 1.0;
}

static double square(double x)
{
  return x * x;
}

static void expectArray(const std::vector<double> &expected, const double *actual, const std::string &call)
{
  for (size_t i = 0; i < expected.size(); i++)
  {
    std::string msg = "After " + call + ", array[" + std::to_string(i) + "] should be " + std::to_string(expected[i]) + " but is " + std::to_string(actual[i]) + ".";
    EXPECT_NEAR(expected[i], actual[i], 1e-9) << Utils::formatError(msg);
  }
}

TEST(ex_0036, AppliesHalf)
{
  double array[] = {1.0, -3.0, 4.5};
  ex_0036_FunctionsPointers(array, 3, half);
  expectArray({0.5, -1.5, 2.25}, array, "ex_0036_FunctionsPointers({1.0, -3.0, 4.5}, 3, half)");
}

TEST(ex_0036, AppliesAddOneAndSquare)
{
  double array[] = {-1.0, 0.0, 2.5, 9.0};
  ex_0036_FunctionsPointers(array, 4, add_one);
  expectArray({0.0, 1.0, 3.5, 10.0}, array, "ex_0036_FunctionsPointers({-1.0, 0.0, 2.5, 9.0}, 4, add_one)");

  double other[] = {3.0, -2.0};
  ex_0036_FunctionsPointers(other, 2, square);
  expectArray({9.0, 4.0}, other, "ex_0036_FunctionsPointers({3.0, -2.0}, 2, square)");
}

TEST(ex_0036, OnlyFirstSizeElements)
{
  double partial[] = {8.0, 6.0};
  ex_0036_FunctionsPointers(partial, 1, half);
  expectArray({4.0, 6.0}, partial, "ex_0036_FunctionsPointers({8.0, 6.0}, 1, half)");

  double untouched[] = {7.0};
  ex_0036_FunctionsPointers(untouched, 0, add_one);
  expectArray({7.0}, untouched, "ex_0036_FunctionsPointers({7.0}, 0, add_one)");
}
