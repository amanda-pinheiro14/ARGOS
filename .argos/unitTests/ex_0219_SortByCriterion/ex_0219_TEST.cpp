extern "C"
{
  #include "../../../Exercises/ex_0219_SortByCriterion/ex_0219_SortByCriterion.h"
}

#include <gtest/gtest.h>

#include <cmath>
#include <cstdlib>
#include <string>

#include "Common/Utils.h"

static int byAbsoluteValue(const void *a, const void *b)
{
  double x = fabs(*(const double *)a);
  double y = fabs(*(const double *)b);
  return (x > y) - (x < y);
}

static void expectArrayEq(const double *expected, const double *actual, int size, const std::string &msg)
{
  for (int i = 0; i < size; ++i)
  {
    EXPECT_DOUBLE_EQ(expected[i], actual[i]) << Utils::formatError(msg + " at index " + std::to_string(i));
  }
}

TEST(ex_0219, Ascending)
{
  double x = 1.25;
  double y = 1.5;
  double negative = -2.5;
  double big = 1000.0;

  EXPECT_LT(ex_0219_Ascending(&x, &y), 0) << Utils::formatError("CHECK ex_0219_Ascending(1.25, 1.5): result must be negative");
  EXPECT_GT(ex_0219_Ascending(&y, &x), 0) << Utils::formatError("CHECK ex_0219_Ascending(1.5, 1.25): result must be positive");
  EXPECT_EQ(0, ex_0219_Ascending(&x, &x)) << Utils::formatError("CHECK ex_0219_Ascending(1.25, 1.25): result must be 0");
  EXPECT_LT(ex_0219_Ascending(&negative, &x), 0) << Utils::formatError("CHECK ex_0219_Ascending(-2.5, 1.25): result must be negative");
  EXPECT_GT(ex_0219_Ascending(&big, &negative), 0) << Utils::formatError("CHECK ex_0219_Ascending(1000.0, -2.5): result must be positive");
}

TEST(ex_0219, Descending)
{
  double x = 1.25;
  double y = 1.5;
  double negative = -2.5;
  double big = 1000.0;

  EXPECT_GT(ex_0219_Descending(&x, &y), 0) << Utils::formatError("CHECK ex_0219_Descending(1.25, 1.5): result must be positive");
  EXPECT_LT(ex_0219_Descending(&y, &x), 0) << Utils::formatError("CHECK ex_0219_Descending(1.5, 1.25): result must be negative");
  EXPECT_EQ(0, ex_0219_Descending(&y, &y)) << Utils::formatError("CHECK ex_0219_Descending(1.5, 1.5): result must be 0");
  EXPECT_GT(ex_0219_Descending(&negative, &x), 0) << Utils::formatError("CHECK ex_0219_Descending(-2.5, 1.25): result must be positive");
  EXPECT_LT(ex_0219_Descending(&big, &negative), 0) << Utils::formatError("CHECK ex_0219_Descending(1000.0, -2.5): result must be negative");
}

TEST(ex_0219, ComparatorsWithQsort)
{
  double array1[] = {2.75, 0.5, -1.25, 3.5, 2.0};
  qsort(array1, 5, sizeof(double), ex_0219_Ascending);
  double expected1[] = {-1.25, 0.5, 2.0, 2.75, 3.5};
  expectArrayEq(expected1, array1, 5, "CHECK qsort({2.75, 0.5, -1.25, 3.5, 2.0}, ex_0219_Ascending): wrong array");

  double array2[] = {-1.25, 0.5, 2.0, 2.75, 3.5};
  qsort(array2, 5, sizeof(double), ex_0219_Descending);
  double expected2[] = {3.5, 2.75, 2.0, 0.5, -1.25};
  expectArrayEq(expected2, array2, 5, "CHECK qsort({-1.25, 0.5, 2.0, 2.75, 3.5}, ex_0219_Descending): wrong array");
}

TEST(ex_0219, SortAscending)
{
  double array1[] = {3.5, -1.25, 2.0, 0.5, 2.75};
  ex_0219_SortByCriterion(array1, 5, ex_0219_Ascending);
  double expected1[] = {-1.25, 0.5, 2.0, 2.75, 3.5};
  expectArrayEq(expected1, array1, 5, "CHECK ex_0219_SortByCriterion({3.5, -1.25, 2.0, 0.5, 2.75}, 5, ex_0219_Ascending): wrong array");

  double array2[] = {1.5, 1.75, 1.25, 1.5};
  ex_0219_SortByCriterion(array2, 4, ex_0219_Ascending);
  double expected2[] = {1.25, 1.5, 1.5, 1.75};
  expectArrayEq(expected2, array2, 4, "CHECK ex_0219_SortByCriterion({1.5, 1.75, 1.25, 1.5}, 4, ex_0219_Ascending): wrong array");

  double array3[] = {4.0, 1.0};
  ex_0219_SortByCriterion(array3, 0, ex_0219_Ascending);
  double expected3[] = {4.0, 1.0};
  expectArrayEq(expected3, array3, 2, "CHECK ex_0219_SortByCriterion({4.0, 1.0}, 0, ex_0219_Ascending): array must be unchanged");

  double array4[] = {0.3, 0.2, 0.1, -0.1, -0.2, -0.3};
  ex_0219_SortByCriterion(array4, 6, ex_0219_Ascending);
  double expected4[] = {-0.3, -0.2, -0.1, 0.1, 0.2, 0.3};
  expectArrayEq(expected4, array4, 6, "CHECK ex_0219_SortByCriterion({0.3, 0.2, 0.1, -0.1, -0.2, -0.3}, 6, ex_0219_Ascending): wrong array");
}

TEST(ex_0219, SortDescending)
{
  double array1[] = {3.5, -1.25, 2.0, 0.5, 2.75};
  ex_0219_SortByCriterion(array1, 5, ex_0219_Descending);
  double expected1[] = {3.5, 2.75, 2.0, 0.5, -1.25};
  expectArrayEq(expected1, array1, 5, "CHECK ex_0219_SortByCriterion({3.5, -1.25, 2.0, 0.5, 2.75}, 5, ex_0219_Descending): wrong array");

  double array2[] = {7.0};
  ex_0219_SortByCriterion(array2, 1, ex_0219_Descending);
  double expected2[] = {7.0};
  expectArrayEq(expected2, array2, 1, "CHECK ex_0219_SortByCriterion({7.0}, 1, ex_0219_Descending): array must be unchanged");

  double array3[] = {1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 1.7, 1.8, 1.9, 2.0};
  ex_0219_SortByCriterion(array3, 10, ex_0219_Descending);
  double expected3[] = {2.0, 1.9, 1.8, 1.7, 1.6, 1.5, 1.4, 1.3, 1.2, 1.1};
  expectArrayEq(expected3, array3, 10, "CHECK ex_0219_SortByCriterion({1.1, 1.2, ..., 2.0}, 10, ex_0219_Descending): wrong array");
}

TEST(ex_0219, SortWithAnyComparator)
{
  double array1[] = {-3.5, 0.25, 2.0, -1.0, 4.75};
  ex_0219_SortByCriterion(array1, 5, byAbsoluteValue);
  double expected1[] = {0.25, -1.0, 2.0, -3.5, 4.75};
  expectArrayEq(expected1, array1, 5, "CHECK ex_0219_SortByCriterion({-3.5, 0.25, 2.0, -1.0, 4.75}, 5, byAbsoluteValue): wrong array");

  double array2[] = {0.5, -1.5, 2.5};
  ex_0219_SortByCriterion(array2, 3, byAbsoluteValue);
  double expected2[] = {0.5, -1.5, 2.5};
  expectArrayEq(expected2, array2, 3, "CHECK ex_0219_SortByCriterion({0.5, -1.5, 2.5}, 3, byAbsoluteValue): array must be unchanged");
}
