// ex_0294_MatrixSumVla.h is not included: it declares a variable-length array parameter,
// which C++ cannot parse, so the tests declare the same C function with the pointer the VLA parameter decays to.
extern "C"
{
  int ex_0294_MatrixSumVla(int nb_rows, int nb_cols, int *m);
}

#include <gtest/gtest.h>

#include <string>

#include "Common/Utils.h"

static const std::string msg = "CHECK ex_0294_MatrixSumVla() result!";

TEST(ex_0294, ReadmeExamples)
{
  int m1[2][3] = {{1, 2, 3}, {4, 5, 6}};
  EXPECT_EQ(21, ex_0294_MatrixSumVla(2, 3, &m1[0][0])) << Utils::formatError(msg + " (README example 1: 2 x 3)");

  int m2[3][2] = {{1, -2}, {3, -4}, {5, -6}};
  EXPECT_EQ(-3, ex_0294_MatrixSumVla(3, 2, &m2[0][0])) << Utils::formatError(msg + " (README example 2: 3 x 2)");

  int m3[1][4] = {{10, 20, 30, 40}};
  EXPECT_EQ(100, ex_0294_MatrixSumVla(1, 4, &m3[0][0])) << Utils::formatError(msg + " (README example 3: 1 x 4)");

  int m4[4][1] = {{7}, {-1}, {0}, {2}};
  EXPECT_EQ(8, ex_0294_MatrixSumVla(4, 1, &m4[0][0])) << Utils::formatError(msg + " (README example 4: 4 x 1)");

  int m5[1][1] = {{42}};
  EXPECT_EQ(42, ex_0294_MatrixSumVla(1, 1, &m5[0][0])) << Utils::formatError(msg + " (README example 5: 1 x 1)");
}

TEST(ex_0294, OnlyMatrixElements)
{
  // A 2 x 3 matrix followed by values that are not part of it.
  int buffer[9] = {1, 2, 3, 4, 5, 6, 1000, 1000, 1000};
  EXPECT_EQ(21, ex_0294_MatrixSumVla(2, 3, buffer)) << Utils::formatError(msg + " (2 x 3, extra values after the matrix)");

  // The same memory seen as a 3 x 2 matrix.
  EXPECT_EQ(21, ex_0294_MatrixSumVla(3, 2, buffer)) << Utils::formatError(msg + " (3 x 2, extra values after the matrix)");

  // A 1 x 2 matrix followed by values that are not part of it.
  EXPECT_EQ(3, ex_0294_MatrixSumVla(1, 2, buffer)) << Utils::formatError(msg + " (1 x 2, extra values after the matrix)");

  // A 2 x 1 matrix followed by values that are not part of it.
  EXPECT_EQ(3, ex_0294_MatrixSumVla(2, 1, buffer)) << Utils::formatError(msg + " (2 x 1, extra values after the matrix)");
}

TEST(ex_0294, LargerMatrix)
{
  int m[5][7];
  for (int i = 0; i < 5; ++i)
  {
    for (int j = 0; j < 7; ++j)
    {
      m[i][j] = i * 7 + j;
    }
  }
  EXPECT_EQ(595, ex_0294_MatrixSumVla(5, 7, &m[0][0])) << Utils::formatError(msg + " (5 x 7, values 0 to 34)");

  int last_column_negative[3][3] = {{1, 2, -100}, {3, 4, -100}, {5, 6, -100}};
  EXPECT_EQ(-279, ex_0294_MatrixSumVla(3, 3, &last_column_negative[0][0])) << Utils::formatError(msg + " (3 x 3, last column negative)");
}

TEST(ex_0294, ZeroAndNegativeSums)
{
  int zeros[2][2] = {{0, 0}, {0, 0}};
  EXPECT_EQ(0, ex_0294_MatrixSumVla(2, 2, &zeros[0][0])) << Utils::formatError(msg + " (2 x 2, all zeros)");

  int cancelling[2][3] = {{5, -3, 8}, {-5, 3, -8}};
  EXPECT_EQ(0, ex_0294_MatrixSumVla(2, 3, &cancelling[0][0])) << Utils::formatError(msg + " (2 x 3, values cancel out)");

  int negatives[3][2] = {{-1, -2}, {-3, -4}, {-5, -6}};
  EXPECT_EQ(-21, ex_0294_MatrixSumVla(3, 2, &negatives[0][0])) << Utils::formatError(msg + " (3 x 2, all negative)");
}

TEST(ex_0294, MatrixNotModified)
{
  int m[2][3] = {{9, -8, 7}, {-6, 5, -4}};
  const int original[2][3] = {{9, -8, 7}, {-6, 5, -4}};

  EXPECT_EQ(3, ex_0294_MatrixSumVla(2, 3, &m[0][0])) << Utils::formatError(msg + " (2 x 3, mixed signs)");

  for (int i = 0; i < 2; ++i)
  {
    for (int j = 0; j < 3; ++j)
    {
      EXPECT_EQ(original[i][j], m[i][j]) << Utils::formatError("CHECK ex_0294_MatrixSumVla() does not modify the matrix! (m[" + std::to_string(i) + "][" + std::to_string(j) + "])");
    }
  }

  int m2[3][2] = {{1, 2}, {3, 4}, {5, 6}};
  const int original2[3][2] = {{1, 2}, {3, 4}, {5, 6}};

  EXPECT_EQ(21, ex_0294_MatrixSumVla(3, 2, &m2[0][0])) << Utils::formatError(msg + " (3 x 2, positive values)");

  for (int i = 0; i < 3; ++i)
  {
    for (int j = 0; j < 2; ++j)
    {
      EXPECT_EQ(original2[i][j], m2[i][j]) << Utils::formatError("CHECK ex_0294_MatrixSumVla() does not modify the matrix! (m2[" + std::to_string(i) + "][" + std::to_string(j) + "])");
    }
  }
}
