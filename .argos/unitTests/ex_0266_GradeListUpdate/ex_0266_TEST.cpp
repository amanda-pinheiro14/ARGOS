extern "C"
{
  #include "../../../Exercises/ex_0266_GradeListUpdate/ex_0266_GradeListUpdate.h"
}

#include <gtest/gtest.h>

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "Common/Utils.h"

static const double TOLERANCE = 1e-9;

// Guard against a cyclic list: no list in these tests holds that many nodes
static const size_t MAX_NODES = 1000;

typedef std::vector<std::pair<int, double>> Pairs;

// Writes a grade value with at least one decimal (3.0, 2.25)
static std::string valueToString(double value)
{
  std::ostringstream text;
  text << std::fixed << std::setprecision(6) << value;
  std::string digits = text.str();
  size_t point = digits.find('.');
  if (point != std::string::npos)
  {
    size_t last = digits.find_last_not_of('0');
    if (last == point)
    {
      last++;
    }
    digits.erase(last + 1);
  }
  return digits;
}

static std::string toString(const Pairs &pairs)
{
  std::ostringstream text;
  text << "{";
  for (size_t i = 0; i < pairs.size(); i++)
  {
    if (i > 0)
    {
      text << ", ";
    }
    text << "(" << pairs[i].first << ", " << valueToString(pairs[i].second) << ")";
  }
  text << "}";
  return text.str();
}

static Pairs listPairs(const GradeList &list)
{
  Pairs pairs;
  for (const Grade *node = list.ptr_first; node != NULL && pairs.size() < MAX_NODES; node = node->ptr_next)
  {
    pairs.push_back(std::make_pair(node->exam_id, node->value));
  }
  return pairs;
}

static void freeList(GradeList *list)
{
  size_t count = 0;
  Grade *node = list->ptr_first;
  while (node != NULL && count < MAX_NODES)
  {
    Grade *next = node->ptr_next;
    free(node);
    node = next;
    count++;
  }
  list->ptr_first = NULL;
}

static Grade *makeNode(int exam_id, double value, Grade *next)
{
  Grade *node = (Grade *)malloc(sizeof(Grade));
  node->exam_id = exam_id;
  node->value = value;
  node->ptr_next = next;
  return node;
}

// Builds the list (3, 5.5), (2, 3.0), (1, 4.5)
static GradeList makeThree()
{
  GradeList list = {makeNode(3, 5.5, makeNode(2, 3.0, makeNode(1, 4.5, NULL)))};
  return list;
}

static void checkPairs(const GradeList &list, const Pairs &expected, const std::string &call)
{
  Pairs actual = listPairs(list);
  bool same = actual.size() == expected.size();
  for (size_t i = 0; same && i < expected.size(); i++)
  {
    same = actual[i].first == expected[i].first && std::fabs(actual[i].second - expected[i].second) <= TOLERANCE;
  }
  EXPECT_TRUE(same) << Utils::formatError(call + ": the list should hold, from the first node to the last, " +
                                          toString(expected) + " but holds " + toString(actual));
}

TEST(ex_0266, ListCreate)
{
  for (int i = 0; i < 2; i++)
  {
    GradeList list = list_create();
    EXPECT_EQ(list.ptr_first, nullptr) << Utils::formatError("list_create(): list.ptr_first should be NULL");
    freeList(&list);
  }
}

TEST(ex_0266, AppendFront)
{
  // Empty list
  GradeList list = {NULL};
  bool ok = list_append_front(&list, 1, 4.5);
  EXPECT_TRUE(ok) << Utils::formatError("list_append_front(&list, 1, 4.5) with an empty list: should return true");
  checkPairs(list, {{1, 4.5}}, "list_append_front(&list, 1, 4.5) with an empty list");
  if (list.ptr_first != NULL)
  {
    EXPECT_EQ(list.ptr_first->ptr_next, nullptr)
        << Utils::formatError("list_append_front(&list, 1, 4.5) with an empty list: list.ptr_first->ptr_next should be NULL");
  }

  // Non-empty list
  Grade *old_first = list.ptr_first;
  ok = list_append_front(&list, 2, 3.0);
  EXPECT_TRUE(ok) << Utils::formatError("list_append_front(&list, 2, 3.0) with list holding {(1, 4.5)}: should return true");
  checkPairs(list, {{2, 3.0}, {1, 4.5}}, "list_append_front(&list, 2, 3.0) with list holding {(1, 4.5)}");
  if (list.ptr_first != NULL && old_first != NULL)
  {
    EXPECT_EQ(list.ptr_first->ptr_next, old_first)
        << Utils::formatError("list_append_front(&list, 2, 3.0) with list holding {(1, 4.5)}: the new first node should "
                              "point to the former first node");
  }

  ok = list_append_front(&list, 3, 5.5);
  EXPECT_TRUE(ok) << Utils::formatError(
      "list_append_front(&list, 3, 5.5) with list holding {(2, 3.0), (1, 4.5)}: should return true");
  checkPairs(list, {{3, 5.5}, {2, 3.0}, {1, 4.5}},
             "list_append_front(&list, 3, 5.5) with list holding {(2, 3.0), (1, 4.5)}");
  freeList(&list);

  // Non-empty list built by the test
  GradeList other = {makeNode(8, 2.25, makeNode(4, 6.0, NULL))};
  old_first = other.ptr_first;
  ok = list_append_front(&other, 12, 3.75);
  EXPECT_TRUE(ok) << Utils::formatError(
      "list_append_front(&other, 12, 3.75) with other holding {(8, 2.25), (4, 6.0)}: should return true");
  checkPairs(other, {{12, 3.75}, {8, 2.25}, {4, 6.0}},
             "list_append_front(&other, 12, 3.75) with other holding {(8, 2.25), (4, 6.0)}");
  if (other.ptr_first != NULL)
  {
    EXPECT_EQ(other.ptr_first->ptr_next, old_first)
        << Utils::formatError("list_append_front(&other, 12, 3.75) with other holding {(8, 2.25), (4, 6.0)}: the new "
                              "first node should point to the former first node");
  }
  freeList(&other);
}

TEST(ex_0266, Update)
{
  const std::string three = " with list holding {(3, 5.5), (2, 3.0), (1, 4.5)}";

  // First node
  GradeList list = makeThree();
  bool ok = list_update(&list, 3, 1.5);
  EXPECT_TRUE(ok) << Utils::formatError("list_update(&list, 3, 1.5)" + three + ": should return true");
  checkPairs(list, {{3, 1.5}, {2, 3.0}, {1, 4.5}}, "list_update(&list, 3, 1.5)" + three);
  freeList(&list);

  // Middle node
  list = makeThree();
  ok = list_update(&list, 2, 4.0);
  EXPECT_TRUE(ok) << Utils::formatError("list_update(&list, 2, 4.0)" + three + ": should return true");
  checkPairs(list, {{3, 5.5}, {2, 4.0}, {1, 4.5}}, "list_update(&list, 2, 4.0)" + three);
  freeList(&list);

  // Last node
  list = makeThree();
  ok = list_update(&list, 1, 6.0);
  EXPECT_TRUE(ok) << Utils::formatError("list_update(&list, 1, 6.0)" + three + ": should return true");
  checkPairs(list, {{3, 5.5}, {2, 3.0}, {1, 6.0}}, "list_update(&list, 1, 6.0)" + three);
  freeList(&list);

  // Absent exam id
  list = makeThree();
  ok = list_update(&list, 7, 6.0);
  EXPECT_FALSE(ok) << Utils::formatError("list_update(&list, 7, 6.0)" + three + ": should return false");
  checkPairs(list, {{3, 5.5}, {2, 3.0}, {1, 4.5}}, "list_update(&list, 7, 6.0)" + three);
  freeList(&list);

  // Empty list
  GradeList empty = {NULL};
  ok = list_update(&empty, 1, 6.0);
  EXPECT_FALSE(ok) << Utils::formatError("list_update(&empty, 1, 6.0) with an empty list: should return false");
  EXPECT_EQ(empty.ptr_first, nullptr)
      << Utils::formatError("list_update(&empty, 1, 6.0) with an empty list: empty.ptr_first should be NULL");

  // Only the first node with the exam id is updated
  GradeList twice = {makeNode(5, 2.0, makeNode(9, 3.0, makeNode(5, 4.0, NULL)))};
  ok = list_update(&twice, 5, 5.25);
  EXPECT_TRUE(ok) << Utils::formatError(
      "list_update(&twice, 5, 5.25) with twice holding {(5, 2.0), (9, 3.0), (5, 4.0)}: should return true");
  checkPairs(twice, {{5, 5.25}, {9, 3.0}, {5, 4.0}},
             "list_update(&twice, 5, 5.25) with twice holding {(5, 2.0), (9, 3.0), (5, 4.0)}");
  freeList(&twice);
}

TEST(ex_0266, GradeListUpdate)
{
  // n = 0
  GradeList empty = ex_0266_GradeListUpdate(NULL, NULL, 0, 1, 6.0);
  EXPECT_EQ(empty.ptr_first, nullptr)
      << Utils::formatError("ex_0266_GradeListUpdate(NULL, NULL, 0, 1, 6.0): list.ptr_first should be NULL");
  freeList(&empty);

  // Update of the last node
  int ids1[] = {10, 20, 30};
  double values1[] = {3.5, 4.0, 5.0};
  GradeList list = ex_0266_GradeListUpdate(ids1, values1, 3, 10, 6.0);
  checkPairs(list, {{30, 5.0}, {20, 4.0}, {10, 6.0}}, "ex_0266_GradeListUpdate({10, 20, 30}, {3.5, 4.0, 5.0}, 3, 10, 6.0)");
  freeList(&list);

  // Update of the first node
  list = ex_0266_GradeListUpdate(ids1, values1, 3, 30, 2.5);
  checkPairs(list, {{30, 2.5}, {20, 4.0}, {10, 3.5}}, "ex_0266_GradeListUpdate({10, 20, 30}, {3.5, 4.0, 5.0}, 3, 30, 2.5)");
  freeList(&list);

  // Duplicate exam id: only the first node from the front is updated
  int ids2[] = {1, 2, 1};
  double values2[] = {2.0, 3.0, 4.0};
  list = ex_0266_GradeListUpdate(ids2, values2, 3, 1, 5.5);
  checkPairs(list, {{1, 5.5}, {2, 3.0}, {1, 2.0}}, "ex_0266_GradeListUpdate({1, 2, 1}, {2.0, 3.0, 4.0}, 3, 1, 5.5)");
  freeList(&list);

  // Absent exam id
  int ids3[] = {1, 2};
  double values3[] = {4.5, 3.0};
  list = ex_0266_GradeListUpdate(ids3, values3, 2, 5, 6.0);
  checkPairs(list, {{2, 3.0}, {1, 4.5}}, "ex_0266_GradeListUpdate({1, 2}, {4.5, 3.0}, 2, 5, 6.0)");
  freeList(&list);

  // Only the first n grades are used
  list = ex_0266_GradeListUpdate(ids1, values1, 2, 20, 1.0);
  checkPairs(list, {{20, 1.0}, {10, 3.5}}, "ex_0266_GradeListUpdate({10, 20, 30}, {3.5, 4.0, 5.0}, 2, 20, 1.0)");
  freeList(&list);
}
