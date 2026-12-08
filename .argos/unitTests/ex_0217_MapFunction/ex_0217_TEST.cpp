extern "C"
{
  #include "../../../Exercises/ex_0217_MapFunction/ex_0217_MapFunction.h"
}

#include <gtest/gtest.h>

#include <string>

#include "Common/Utils.h"

static const int SENTINEL = -12345;

static int square(int x)
{
  return x * x;
}

static int negate(int x)
{
  return -x;
}

static int addTen(int x)
{
  return x + 10;
}

static int tripleMinusOne(int x)
{
  return 3 * x - 1;
}

static void fillWithSentinel(int *array, int size)
{
  for (int i = 0; i < size; ++i)
  {
    array[i] = SENTINEL;
  }
}

static void expectArrayEq(const int *expected, const int *actual, int size, const std::string &msg)
{
  for (int i = 0; i < size; ++i)
  {
    EXPECT_EQ(expected[i], actual[i]) << Utils::formatError(msg + " at index " + std::to_string(i));
  }
}

TEST(ex_0217, ReadmeExamples)
{
  int source1[] = {1, -2, 3, 4};
  int destination1[4];
  fillWithSentinel(destination1, 4);
  ex_0217_MapFunction(source1, destination1, 4, square);
  int expected1[] = {1, 4, 9, 16};
  int original1[] = {1, -2, 3, 4};
  expectArrayEq(expected1, destination1, 4, "CHECK ex_0217_MapFunction({1, -2, 3, 4}, destination, 4, square): wrong destination");
  expectArrayEq(original1, source1, 4, "CHECK ex_0217_MapFunction({1, -2, 3, 4}, destination, 4, square): source must be unchanged");

  int source2[] = {5, 0, -7};
  int destination2[3];
  fillWithSentinel(destination2, 3);
  ex_0217_MapFunction(source2, destination2, 3, negate);
  int expected2[] = {-5, 0, 7};
  expectArrayEq(expected2, destination2, 3, "CHECK ex_0217_MapFunction({5, 0, -7}, destination, 3, negate): wrong destination");

  int source3[] = {8};
  int destination3[] = {42};
  ex_0217_MapFunction(source3, destination3, 0, square);
  int expected3[] = {42};
  expectArrayEq(expected3, destination3, 1, "CHECK ex_0217_MapFunction({8}, {42}, 0, square): destination must be unchanged");
}

TEST(ex_0217, OtherFunctions)
{
  int source[] = {0, 7, -3, 12, -10};
  int original[] = {0, 7, -3, 12, -10};

  int destination1[5];
  fillWithSentinel(destination1, 5);
  ex_0217_MapFunction(source, destination1, 5, addTen);
  int expected1[] = {10, 17, 7, 22, 0};
  expectArrayEq(expected1, destination1, 5, "CHECK ex_0217_MapFunction({0, 7, -3, 12, -10}, destination, 5, addTen): wrong destination");

  int destination2[5];
  fillWithSentinel(destination2, 5);
  ex_0217_MapFunction(source, destination2, 5, tripleMinusOne);
  int expected2[] = {-1, 20, -10, 35, -31};
  expectArrayEq(expected2, destination2, 5, "CHECK ex_0217_MapFunction({0, 7, -3, 12, -10}, destination, 5, tripleMinusOne): wrong destination");

  expectArrayEq(original, source, 5, "CHECK ex_0217_MapFunction(source, destination, 5, ...): source must be unchanged");
}

TEST(ex_0217, SingleElement)
{
  int source[] = {-6};

  int destination1[1];
  fillWithSentinel(destination1, 1);
  ex_0217_MapFunction(source, destination1, 1, square);
  int expected1[] = {36};
  expectArrayEq(expected1, destination1, 1, "CHECK ex_0217_MapFunction({-6}, destination, 1, square): wrong destination");

  int destination2[1];
  fillWithSentinel(destination2, 1);
  ex_0217_MapFunction(source, destination2, 1, negate);
  int expected2[] = {6};
  expectArrayEq(expected2, destination2, 1, "CHECK ex_0217_MapFunction({-6}, destination, 1, negate): wrong destination");

  int original[] = {-6};
  expectArrayEq(original, source, 1, "CHECK ex_0217_MapFunction({-6}, destination, 1, ...): source must be unchanged");
}
