extern "C"
{
  #include "../../../Exercises/ex_0215_ApplyCallback/ex_0215_ApplyCallback.h"
}

#include <gtest/gtest.h>

#include <cstdio>
#include <string>
#include <vector>

#include "Common/Utils.h"

static std::vector<int> recordedPositions;

static void print_position(int position)
{
  printf("event at %d\n", position);
}

static void record_position(int position)
{
  recordedPositions.push_back(position);
}

static std::string positionsToString(const std::vector<int> &positions)
{
  std::string text = "{";
  for (size_t i = 0; i < positions.size(); ++i)
  {
    if (i > 0)
    {
      text += ", ";
    }
    text += std::to_string(positions[i]);
  }
  return text + "}";
}

static void expectRecordedPositions(const std::vector<int> &expected, const std::string &call)
{
  EXPECT_EQ(expected, recordedPositions)
      << Utils::formatError("CHECK " + call + ": handler called with " + positionsToString(recordedPositions)
                            + ", expected " + positionsToString(expected));
}

static std::string captureApplyCallback(const int *events, int count, int code, int *calls)
{
  testing::internal::CaptureStdout();
  *calls = ex_0215_ApplyCallback(events, count, code, print_position);
  fflush(stdout);
  return testing::internal::GetCapturedStdout();
}

TEST(ex_0215, ReadmeExamples)
{
  int calls = 0;

  int events1[] = {3, 1, 3, 2, 3};
  std::string output1 = captureApplyCallback(events1, 5, 3, &calls);
  EXPECT_EQ("event at 0\nevent at 2\nevent at 4\n", output1)
      << Utils::formatError("CHECK ex_0215_ApplyCallback({3, 1, 3, 2, 3}, 5, 3, print_position): wrong output");
  EXPECT_EQ(3, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({3, 1, 3, 2, 3}, 5, 3, print_position): wrong return value");

  int events2[] = {7, -2, 5, -2};
  std::string output2 = captureApplyCallback(events2, 4, -2, &calls);
  EXPECT_EQ("event at 1\nevent at 3\n", output2)
      << Utils::formatError("CHECK ex_0215_ApplyCallback({7, -2, 5, -2}, 4, -2, print_position): wrong output");
  EXPECT_EQ(2, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({7, -2, 5, -2}, 4, -2, print_position): wrong return value");

  int events3[] = {1, 2, 4};
  std::string output3 = captureApplyCallback(events3, 3, 9, &calls);
  EXPECT_EQ("", output3) << Utils::formatError("CHECK ex_0215_ApplyCallback({1, 2, 4}, 3, 9, print_position): nothing must be printed");
  EXPECT_EQ(0, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({1, 2, 4}, 3, 9, print_position): wrong return value");

  int events4[] = {5, 5, 5};
  testing::internal::CaptureStdout();
  calls = ex_0215_ApplyCallback(events4, 3, 5, NULL);
  fflush(stdout);
  std::string output4 = testing::internal::GetCapturedStdout();
  EXPECT_EQ("", output4) << Utils::formatError("CHECK ex_0215_ApplyCallback({5, 5, 5}, 3, 5, NULL): nothing must be printed");
  EXPECT_EQ(0, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({5, 5, 5}, 3, 5, NULL): wrong return value");
}

TEST(ex_0215, HandlerReceivesPositionsInOrder)
{
  int events[] = {4, 8, 4, 4, 0, 8};
  const int original[] = {4, 8, 4, 4, 0, 8};
  int calls = 0;

  recordedPositions.clear();
  calls = ex_0215_ApplyCallback(events, 6, 4, record_position);
  expectRecordedPositions({0, 2, 3}, "ex_0215_ApplyCallback({4, 8, 4, 4, 0, 8}, 6, 4, record_position)");
  EXPECT_EQ(3, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({4, 8, 4, 4, 0, 8}, 6, 4, record_position): wrong return value");

  recordedPositions.clear();
  calls = ex_0215_ApplyCallback(events, 6, 8, record_position);
  expectRecordedPositions({1, 5}, "ex_0215_ApplyCallback({4, 8, 4, 4, 0, 8}, 6, 8, record_position)");
  EXPECT_EQ(2, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({4, 8, 4, 4, 0, 8}, 6, 8, record_position): wrong return value");

  recordedPositions.clear();
  calls = ex_0215_ApplyCallback(events, 6, 0, record_position);
  expectRecordedPositions({4}, "ex_0215_ApplyCallback({4, 8, 4, 4, 0, 8}, 6, 0, record_position)");
  EXPECT_EQ(1, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({4, 8, 4, 4, 0, 8}, 6, 0, record_position): wrong return value");

  recordedPositions.clear();
  calls = ex_0215_ApplyCallback(events, 6, 6, record_position);
  expectRecordedPositions({}, "ex_0215_ApplyCallback({4, 8, 4, 4, 0, 8}, 6, 6, record_position)");
  EXPECT_EQ(0, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({4, 8, 4, 4, 0, 8}, 6, 6, record_position): wrong return value");

  for (int i = 0; i < 6; ++i)
  {
    EXPECT_EQ(original[i], events[i])
        << Utils::formatError("CHECK ex_0215_ApplyCallback(events, 6, ...): events must be unchanged at index " + std::to_string(i));
  }
}

TEST(ex_0215, AllEventsMatch)
{
  int events[] = {-1, -1, -1, -1};
  int calls = 0;

  recordedPositions.clear();
  calls = ex_0215_ApplyCallback(events, 4, -1, record_position);
  expectRecordedPositions({0, 1, 2, 3}, "ex_0215_ApplyCallback({-1, -1, -1, -1}, 4, -1, record_position)");
  EXPECT_EQ(4, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({-1, -1, -1, -1}, 4, -1, record_position): wrong return value");

  recordedPositions.clear();
  calls = ex_0215_ApplyCallback(events, 4, 1, record_position);
  expectRecordedPositions({}, "ex_0215_ApplyCallback({-1, -1, -1, -1}, 4, 1, record_position)");
  EXPECT_EQ(0, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({-1, -1, -1, -1}, 4, 1, record_position): wrong return value");
}

TEST(ex_0215, CountLimitsTheScan)
{
  int events[] = {2, 9, 2, 2, 2};
  int calls = 0;

  recordedPositions.clear();
  calls = ex_0215_ApplyCallback(events, 3, 2, record_position);
  expectRecordedPositions({0, 2}, "ex_0215_ApplyCallback({2, 9, 2, 2, 2}, 3, 2, record_position)");
  EXPECT_EQ(2, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({2, 9, 2, 2, 2}, 3, 2, record_position): wrong return value");

  recordedPositions.clear();
  calls = ex_0215_ApplyCallback(events, 1, 2, record_position);
  expectRecordedPositions({0}, "ex_0215_ApplyCallback({2, 9, 2, 2, 2}, 1, 2, record_position)");
  EXPECT_EQ(1, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({2, 9, 2, 2, 2}, 1, 2, record_position): wrong return value");

  recordedPositions.clear();
  calls = ex_0215_ApplyCallback(events, 0, 2, record_position);
  expectRecordedPositions({}, "ex_0215_ApplyCallback({2, 9, 2, 2, 2}, 0, 2, record_position)");
  EXPECT_EQ(0, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({2, 9, 2, 2, 2}, 0, 2, record_position): wrong return value");
}

TEST(ex_0215, NullHandler)
{
  int events[] = {6, 1, 6};
  int calls = 0;

  calls = ex_0215_ApplyCallback(events, 3, 6, NULL);
  EXPECT_EQ(0, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({6, 1, 6}, 3, 6, NULL): wrong return value");

  recordedPositions.clear();
  calls = ex_0215_ApplyCallback(events, 3, 6, record_position);
  expectRecordedPositions({0, 2}, "ex_0215_ApplyCallback({6, 1, 6}, 3, 6, record_position)");
  EXPECT_EQ(2, calls) << Utils::formatError("CHECK ex_0215_ApplyCallback({6, 1, 6}, 3, 6, record_position): wrong return value");
}
