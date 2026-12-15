extern "C"
{
  #include "../../../Exercises/ex_0265_TemperatureListCreate/ex_0265_TemperatureListCreate.h"
}

#include <gtest/gtest.h>

#include <cmath>
#include <cstdlib>
#include <sstream>
#include <string>
#include <vector>

#include "Common/Utils.h"

static const double TOLERANCE = 1e-9;

// Guard against a cyclic list: no list in these tests holds that many nodes
static const size_t MAX_NODES = 1000;

static std::string toString(const std::vector<double> &values)
{
  std::ostringstream text;
  text << "{";
  for (size_t i = 0; i < values.size(); i++)
  {
    if (i > 0)
    {
      text << ", ";
    }
    text << values[i];
  }
  text << "}";
  return text.str();
}

static std::vector<double> listValues(const TemperatureList &list)
{
  std::vector<double> values;
  for (const Temperature *node = list.ptr_first; node != NULL && values.size() < MAX_NODES; node = node->ptr_next)
  {
    values.push_back(node->celsius);
  }
  return values;
}

static void freeList(TemperatureList *list)
{
  size_t count = 0;
  Temperature *node = list->ptr_first;
  while (node != NULL && count < MAX_NODES)
  {
    Temperature *next = node->ptr_next;
    free(node);
    node = next;
    count++;
  }
  list->ptr_first = NULL;
}

static Temperature *makeNode(double celsius, Temperature *next)
{
  Temperature *node = (Temperature *)malloc(sizeof(Temperature));
  node->celsius = celsius;
  node->ptr_next = next;
  return node;
}

static void checkValues(const TemperatureList &list, const std::vector<double> &expected, const std::string &call)
{
  std::vector<double> actual = listValues(list);
  bool same = actual.size() == expected.size();
  for (size_t i = 0; same && i < expected.size(); i++)
  {
    same = std::fabs(actual[i] - expected[i]) <= TOLERANCE;
  }
  EXPECT_TRUE(same) << Utils::formatError(call + ": the list should hold, from the first node to the last, " +
                                          toString(expected) + " but holds " + toString(actual));
}

TEST(ex_0265, ListCreate)
{
  for (int i = 0; i < 2; i++)
  {
    TemperatureList list = list_create();
    EXPECT_EQ(list.ptr_first, nullptr) << Utils::formatError("list_create(): list.ptr_first should be NULL");
    freeList(&list);
  }
}

TEST(ex_0265, AppendFront)
{
  // Empty list
  TemperatureList list = {NULL};
  bool ok = list_append_front(&list, 21.5);
  EXPECT_TRUE(ok) << Utils::formatError("list_append_front(&list, 21.5) with an empty list: should return true");
  checkValues(list, {21.5}, "list_append_front(&list, 21.5) with an empty list");
  if (list.ptr_first != NULL)
  {
    EXPECT_EQ(list.ptr_first->ptr_next, nullptr)
        << Utils::formatError("list_append_front(&list, 21.5) with an empty list: list.ptr_first->ptr_next should be NULL");
  }

  // Non-empty list
  Temperature *old_first = list.ptr_first;
  ok = list_append_front(&list, -3.0);
  EXPECT_TRUE(ok) << Utils::formatError("list_append_front(&list, -3.0) with list holding {21.5}: should return true");
  checkValues(list, {-3.0, 21.5}, "list_append_front(&list, -3.0) with list holding {21.5}");
  if (list.ptr_first != NULL && old_first != NULL)
  {
    EXPECT_EQ(list.ptr_first->ptr_next, old_first)
        << Utils::formatError("list_append_front(&list, -3.0) with list holding {21.5}: the new first node should point to "
                              "the former first node");
  }
  freeList(&list);

  // Non-empty list built by the test
  TemperatureList other = {makeNode(8.75, makeNode(0.5, NULL))};
  old_first = other.ptr_first;
  ok = list_append_front(&other, 100.0);
  EXPECT_TRUE(ok) << Utils::formatError("list_append_front(&other, 100.0) with other holding {8.75, 0.5}: should return true");
  checkValues(other, {100.0, 8.75, 0.5}, "list_append_front(&other, 100.0) with other holding {8.75, 0.5}");
  if (other.ptr_first != NULL)
  {
    EXPECT_EQ(other.ptr_first->ptr_next, old_first)
        << Utils::formatError("list_append_front(&other, 100.0) with other holding {8.75, 0.5}: the new first node "
                              "should point to the former first node");
  }
  freeList(&other);
}

TEST(ex_0265, CreateFromArray)
{
  // n = 0
  TemperatureList empty = ex_0265_TemperatureListCreate(NULL, 0);
  EXPECT_EQ(empty.ptr_first, nullptr)
      << Utils::formatError("ex_0265_TemperatureListCreate(NULL, 0): list.ptr_first should be NULL");
  freeList(&empty);

  // n = 1
  double one[] = {7.0};
  TemperatureList single = ex_0265_TemperatureListCreate(one, 1);
  checkValues(single, {7.0}, "ex_0265_TemperatureListCreate({7.0}, 1)");
  freeList(&single);

  // Several values
  double three[] = {12.5, -4.0, 30.25};
  TemperatureList list = ex_0265_TemperatureListCreate(three, 3);
  checkValues(list, {30.25, -4.0, 12.5}, "ex_0265_TemperatureListCreate({12.5, -4.0, 30.25}, 3)");
  freeList(&list);

  double five[] = {1.5, 2.5, -0.75, 18.0, -40.0};
  TemperatureList longer = ex_0265_TemperatureListCreate(five, 5);
  checkValues(longer, {-40.0, 18.0, -0.75, 2.5, 1.5}, "ex_0265_TemperatureListCreate({1.5, 2.5, -0.75, 18.0, -40.0}, 5)");
  freeList(&longer);

  // Only the first n values are used
  TemperatureList prefix = ex_0265_TemperatureListCreate(five, 2);
  checkValues(prefix, {2.5, 1.5}, "ex_0265_TemperatureListCreate({1.5, 2.5, -0.75, 18.0, -40.0}, 2)");
  freeList(&prefix);
}
