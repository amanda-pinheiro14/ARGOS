extern "C"
{
  #include "../../../Exercises/ex_0295_SumOf/ex_0295_SumOf.h"
}

#include <gtest/gtest.h>

#include <string>

#include "Common/Utils.h"

static void checkSum(int expected, int actual, const std::string &call)
{
  auto msg = std::string("CHECK ") + call + " returns " + std::to_string(expected) + "!";

  EXPECT_EQ(expected, actual) << Utils::formatError(msg);
}

TEST(ex_0295, ReadmeExamples)
{
  checkSum(6, ex_0295_SumOf(3, 1, 2, 3), "ex_0295_SumOf(3, 1, 2, 3)");
  checkSum(-7, ex_0295_SumOf(5, 10, -4, 7, 0, -20), "ex_0295_SumOf(5, 10, -4, 7, 0, -20)");
  checkSum(42, ex_0295_SumOf(1, 42), "ex_0295_SumOf(1, 42)");
  checkSum(0, ex_0295_SumOf(0), "ex_0295_SumOf(0)");
}

TEST(ex_0295, SingleValue)
{
  checkSum(-15, ex_0295_SumOf(1, -15), "ex_0295_SumOf(1, -15)");
  checkSum(0, ex_0295_SumOf(1, 0), "ex_0295_SumOf(1, 0)");
  checkSum(1000, ex_0295_SumOf(1, 1000), "ex_0295_SumOf(1, 1000)");
}

TEST(ex_0295, SeveralValues)
{
  checkSum(5, ex_0295_SumOf(2, 2, 3), "ex_0295_SumOf(2, 2, 3)");
  checkSum(-12, ex_0295_SumOf(3, -3, -4, -5), "ex_0295_SumOf(3, -3, -4, -5)");
  checkSum(0, ex_0295_SumOf(4, 5, -5, 8, -8), "ex_0295_SumOf(4, 5, -5, 8, -8)");
  checkSum(55, ex_0295_SumOf(10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10), "ex_0295_SumOf(10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10)");
}

TEST(ex_0295, LargeValues)
{
  checkSum(2000000000, ex_0295_SumOf(2, 1000000000, 1000000000), "ex_0295_SumOf(2, 1000000000, 1000000000)");
  checkSum(-2000000000, ex_0295_SumOf(2, -1000000000, -1000000000), "ex_0295_SumOf(2, -1000000000, -1000000000)");
  checkSum(1, ex_0295_SumOf(3, 2000000000, -1999999999, 0), "ex_0295_SumOf(3, 2000000000, -1999999999, 0)");
}
