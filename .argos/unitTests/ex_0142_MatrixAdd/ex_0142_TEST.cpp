extern "C"
{
  #include "../../../Exercises/ex_0142_MatrixAdd/ex_0142_MatrixAdd.h"
}

#include <gtest/gtest.h>

#include <string>

#include "Common/Utils.h"

static const int SENTINEL = -12345;

static void fillWithSentinel(int matrix[][NB_COLS], int nbRows)
{
  for (int i = 0; i < nbRows; ++i)
  {
    for (int j = 0; j < NB_COLS; ++j)
    {
      matrix[i][j] = SENTINEL;
    }
  }
}

static void expectMatrixEq(int expected[][NB_COLS], int actual[][NB_COLS], int nbRows, const std::string &msg)
{
  for (int i = 0; i < nbRows; ++i)
  {
    for (int j = 0; j < NB_COLS; ++j)
    {
      EXPECT_EQ(expected[i][j], actual[i][j])
          << Utils::formatError(msg + " at [" + std::to_string(i) + "][" + std::to_string(j) + "]");
    }
  }
}

TEST(ex_0142, ReadmeExample)
{
  int a[][NB_COLS] = {{1, 2, 3}, {4, 5, 6}};
  int b[][NB_COLS] = {{10, -2, 0}, {-4, 7, 1}};
  int result[2][NB_COLS];
  fillWithSentinel(result, 2);

  ex_0142_MatrixAdd(a, b, result, 2);

  auto msg = std::string("CHECK ex_0142_MatrixAdd(a, b, result, 2) (README example)");
  int expected[][NB_COLS] = {{11, 0, 3}, {0, 12, 7}};
  expectMatrixEq(expected, result, 2, msg + ": wrong result");

  int originalA[][NB_COLS] = {{1, 2, 3}, {4, 5, 6}};
  int originalB[][NB_COLS] = {{10, -2, 0}, {-4, 7, 1}};
  expectMatrixEq(originalA, a, 2, msg + ": a must be unchanged");
  expectMatrixEq(originalB, b, 2, msg + ": b must be unchanged");
}

TEST(ex_0142, SingleRow)
{
  int a[][NB_COLS] = {{7, -3, 0}};
  int b[][NB_COLS] = {{-7, -5, 9}};
  int result[1][NB_COLS];
  fillWithSentinel(result, 1);

  ex_0142_MatrixAdd(a, b, result, 1);

  int expected[][NB_COLS] = {{0, -8, 9}};
  expectMatrixEq(expected, result, 1, "CHECK ex_0142_MatrixAdd(a, b, result, 1) (one row): wrong result");
}

TEST(ex_0142, SeveralRows)
{
  int a[][NB_COLS] = {{1, 1, 1}, {-20, 30, 0}, {100, -100, 50}, {0, 0, 0}};
  int b[][NB_COLS] = {{2, 3, 4}, {20, -10, 5}, {-1, 1, 50}, {-6, 8, -2}};
  int result[4][NB_COLS];
  fillWithSentinel(result, 4);

  ex_0142_MatrixAdd(a, b, result, 4);

  auto msg = std::string("CHECK ex_0142_MatrixAdd(a, b, result, 4) (four rows)");
  int expected[][NB_COLS] = {{3, 4, 5}, {0, 20, 5}, {99, -99, 100}, {-6, 8, -2}};
  expectMatrixEq(expected, result, 4, msg + ": wrong result");

  int originalA[][NB_COLS] = {{1, 1, 1}, {-20, 30, 0}, {100, -100, 50}, {0, 0, 0}};
  int originalB[][NB_COLS] = {{2, 3, 4}, {20, -10, 5}, {-1, 1, 50}, {-6, 8, -2}};
  expectMatrixEq(originalA, a, 4, msg + ": a must be unchanged");
  expectMatrixEq(originalB, b, 4, msg + ": b must be unchanged");
}
