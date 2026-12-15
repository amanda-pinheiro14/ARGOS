extern "C"
{
  #include "../../../Exercises/ex_0275_StudentListDelete/ex_0275_StudentListDelete.h"
}

#include <gtest/gtest.h>

#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "Common/Utils.h"

// Guard against a cyclic list: no list in these tests holds that many nodes
static const size_t MAX_NODES = 1000;

// Size of the name member of a node
static const size_t NAME_SIZE = 20;

typedef std::vector<std::pair<int, std::string>> Pairs;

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
    text << "(" << pairs[i].first << ", \"" << pairs[i].second << "\")";
  }
  text << "}";
  return text.str();
}

// Reads the name of a node without going past its 20 characters
static std::string nodeName(const Student *node)
{
  size_t length = 0;
  while (length < NAME_SIZE && node->name[length] != '\0')
  {
    length++;
  }
  return std::string(node->name, length);
}

static Pairs listPairs(const StudentList &list)
{
  Pairs pairs;
  for (const Student *node = list.ptr_first; node != NULL && pairs.size() < MAX_NODES; node = node->ptr_next)
  {
    pairs.push_back(std::make_pair(node->id, nodeName(node)));
  }
  return pairs;
}

// Returns the last node reached from ptr_first, or NULL if the list is empty
static const Student *lastNode(const StudentList &list)
{
  const Student *last = NULL;
  size_t count = 0;
  for (const Student *node = list.ptr_first; node != NULL && count < MAX_NODES; node = node->ptr_next)
  {
    last = node;
    count++;
  }
  return last;
}

static void freeList(StudentList *list)
{
  size_t count = 0;
  Student *node = list->ptr_first;
  while (node != NULL && count < MAX_NODES)
  {
    Student *next = node->ptr_next;
    free(node);
    node = next;
    count++;
  }
  list->ptr_first = NULL;
  list->ptr_last = NULL;
}

static Student *makeNode(int id, const char *name, Student *next)
{
  Student *node = (Student *)malloc(sizeof(Student));
  node->id = id;
  strcpy(node->name, name);
  node->ptr_next = next;
  return node;
}

// Builds a list by naming its members, whatever their declaration order
static StudentList makeList(Student *first, Student *last)
{
  StudentList list;
  list.ptr_first = first;
  list.ptr_last = last;
  return list;
}

// Builds the list (12, "Alice"), (7, "Bob"), (31, "Chloe")
static StudentList makeThree()
{
  Student *last = makeNode(31, "Chloe", NULL);
  return makeList(makeNode(12, "Alice", makeNode(7, "Bob", last)), last);
}

// Checks the nodes from ptr_first to the end, then ptr_last
static void checkList(const StudentList &list, const Pairs &expected, const std::string &call)
{
  Pairs actual = listPairs(list);
  EXPECT_TRUE(actual == expected) << Utils::formatError(call + ": the list should hold, from the first node to the last, " +
                                                        toString(expected) + " but holds " + toString(actual));
  if (expected.empty())
  {
    EXPECT_EQ(list.ptr_first, nullptr) << Utils::formatError(call + ": list.ptr_first should be NULL");
    EXPECT_EQ(list.ptr_last, nullptr) << Utils::formatError(call + ": list.ptr_last should be NULL");
  }
  else
  {
    EXPECT_EQ(list.ptr_last, lastNode(list)) << Utils::formatError(call + ": list.ptr_last should point to the last node");
  }
}

TEST(ex_0275, ListCreate)
{
  for (int i = 0; i < 2; i++)
  {
    StudentList list = list_create();
    EXPECT_EQ(list.ptr_first, nullptr) << Utils::formatError("list_create(): list.ptr_first should be NULL");
    EXPECT_EQ(list.ptr_last, nullptr) << Utils::formatError("list_create(): list.ptr_last should be NULL");
    freeList(&list);
  }
}

TEST(ex_0275, AppendBack)
{
  // Empty list
  StudentList list = makeList(NULL, NULL);
  bool ok = list_append_back(&list, 12, "Alice");
  EXPECT_TRUE(ok) << Utils::formatError("list_append_back(&list, 12, \"Alice\") with an empty list: should return true");
  checkList(list, {{12, "Alice"}}, "list_append_back(&list, 12, \"Alice\") with an empty list");
  EXPECT_EQ(list.ptr_first, list.ptr_last) << Utils::formatError(
      "list_append_back(&list, 12, \"Alice\") with an empty list: list.ptr_first and list.ptr_last should point to the "
      "same node");

  // Non-empty list
  ok = list_append_back(&list, 7, "Bob");
  EXPECT_TRUE(ok) << Utils::formatError(
      "list_append_back(&list, 7, \"Bob\") with list holding {(12, \"Alice\")}: should return true");
  checkList(list, {{12, "Alice"}, {7, "Bob"}}, "list_append_back(&list, 7, \"Bob\") with list holding {(12, \"Alice\")}");

  ok = list_append_back(&list, 31, "Chloe");
  EXPECT_TRUE(ok) << Utils::formatError(
      "list_append_back(&list, 31, \"Chloe\") with list holding {(12, \"Alice\"), (7, \"Bob\")}: should return true");
  checkList(list, {{12, "Alice"}, {7, "Bob"}, {31, "Chloe"}},
            "list_append_back(&list, 31, \"Chloe\") with list holding {(12, \"Alice\"), (7, \"Bob\")}");
  freeList(&list);

  // Non-empty list built by the test: the new node follows the node ptr_last points to
  Student *old_last = makeNode(4, "Dan", NULL);
  StudentList other = makeList(makeNode(9, "Eva", old_last), old_last);
  char name[NAME_SIZE] = "Frida";
  ok = list_append_back(&other, 15, name);
  strcpy(name, "Gus");
  const std::string call = "list_append_back(&other, 15, \"Frida\") with other holding {(9, \"Eva\"), (4, \"Dan\")}";
  EXPECT_TRUE(ok) << Utils::formatError(call + ": should return true");
  checkList(other, {{9, "Eva"}, {4, "Dan"}, {15, "Frida"}}, call + " (the node should hold a copy of the name)");
  if (other.ptr_last != NULL)
  {
    EXPECT_EQ(old_last->ptr_next, other.ptr_last)
        << Utils::formatError(call + ": the former last node should point to the new node");
  }
  freeList(&other);
}

TEST(ex_0275, Update)
{
  const std::string three = " with list holding {(12, \"Alice\"), (7, \"Bob\"), (31, \"Chloe\")}";

  // First node
  StudentList list = makeThree();
  bool ok = list_update(&list, 12, "Anna");
  EXPECT_TRUE(ok) << Utils::formatError("list_update(&list, 12, \"Anna\")" + three + ": should return true");
  checkList(list, {{12, "Anna"}, {7, "Bob"}, {31, "Chloe"}}, "list_update(&list, 12, \"Anna\")" + three);
  freeList(&list);

  // Middle node
  list = makeThree();
  ok = list_update(&list, 7, "Bruno");
  EXPECT_TRUE(ok) << Utils::formatError("list_update(&list, 7, \"Bruno\")" + three + ": should return true");
  checkList(list, {{12, "Alice"}, {7, "Bruno"}, {31, "Chloe"}}, "list_update(&list, 7, \"Bruno\")" + three);
  freeList(&list);

  // Last node, with a name that is then overwritten by the caller
  list = makeThree();
  char name[NAME_SIZE] = "Clara";
  ok = list_update(&list, 31, name);
  strcpy(name, "Zed");
  EXPECT_TRUE(ok) << Utils::formatError("list_update(&list, 31, \"Clara\")" + three + ": should return true");
  checkList(list, {{12, "Alice"}, {7, "Bob"}, {31, "Clara"}},
            "list_update(&list, 31, \"Clara\")" + three + " (the node should hold a copy of the name)");
  freeList(&list);

  // Absent id
  list = makeThree();
  ok = list_update(&list, 99, "Zoe");
  EXPECT_FALSE(ok) << Utils::formatError("list_update(&list, 99, \"Zoe\")" + three + ": should return false");
  checkList(list, {{12, "Alice"}, {7, "Bob"}, {31, "Chloe"}}, "list_update(&list, 99, \"Zoe\")" + three);
  freeList(&list);

  // Empty list
  StudentList empty = makeList(NULL, NULL);
  ok = list_update(&empty, 1, "Zoe");
  EXPECT_FALSE(ok) << Utils::formatError("list_update(&empty, 1, \"Zoe\") with an empty list: should return false");
  checkList(empty, {}, "list_update(&empty, 1, \"Zoe\") with an empty list");

  // Only the first student with the id is updated
  Student *last = makeNode(5, "Lea", NULL);
  StudentList twice = makeList(makeNode(5, "Ines", makeNode(9, "Jules", last)), last);
  const std::string call = "list_update(&twice, 5, \"Iris\") with twice holding {(5, \"Ines\"), (9, \"Jules\"), (5, \"Lea\")}";
  ok = list_update(&twice, 5, "Iris");
  EXPECT_TRUE(ok) << Utils::formatError(call + ": should return true");
  checkList(twice, {{5, "Iris"}, {9, "Jules"}, {5, "Lea"}}, call);
  freeList(&twice);
}

TEST(ex_0275, Delete)
{
  const std::string three = " with list holding {(12, \"Alice\"), (7, \"Bob\"), (31, \"Chloe\")}";

  // First node
  StudentList list = makeThree();
  bool ok = list_delete(&list, 12);
  EXPECT_TRUE(ok) << Utils::formatError("list_delete(&list, 12)" + three + ": should return true");
  checkList(list, {{7, "Bob"}, {31, "Chloe"}}, "list_delete(&list, 12)" + three);
  freeList(&list);

  // Middle node
  list = makeThree();
  ok = list_delete(&list, 7);
  EXPECT_TRUE(ok) << Utils::formatError("list_delete(&list, 7)" + three + ": should return true");
  checkList(list, {{12, "Alice"}, {31, "Chloe"}}, "list_delete(&list, 7)" + three);
  freeList(&list);

  // Last node: ptr_last moves to the node before it
  list = makeThree();
  ok = list_delete(&list, 31);
  EXPECT_TRUE(ok) << Utils::formatError("list_delete(&list, 31)" + three + ": should return true");
  checkList(list, {{12, "Alice"}, {7, "Bob"}}, "list_delete(&list, 31)" + three);
  freeList(&list);

  // First node of a two-node list: ptr_first and ptr_last point to the remaining node
  Student *second = makeNode(7, "Bruno", NULL);
  StudentList pair = makeList(makeNode(12, "Alice", second), second);
  const std::string two = "list_delete(&pair, 12) with pair holding {(12, \"Alice\"), (7, \"Bruno\")}";
  ok = list_delete(&pair, 12);
  EXPECT_TRUE(ok) << Utils::formatError(two + ": should return true");
  checkList(pair, {{7, "Bruno"}}, two);
  EXPECT_EQ(pair.ptr_first, pair.ptr_last)
      << Utils::formatError(two + ": pair.ptr_first and pair.ptr_last should point to the same node");
  freeList(&pair);

  // Absent id
  list = makeThree();
  ok = list_delete(&list, 99);
  EXPECT_FALSE(ok) << Utils::formatError("list_delete(&list, 99)" + three + ": should return false");
  checkList(list, {{12, "Alice"}, {7, "Bob"}, {31, "Chloe"}}, "list_delete(&list, 99)" + three);
  freeList(&list);

  // Only node: the list becomes empty
  Student *only = makeNode(7, "Bruno", NULL);
  StudentList single = makeList(only, only);
  ok = list_delete(&single, 12);
  EXPECT_FALSE(ok) << Utils::formatError("list_delete(&single, 12) with single holding {(7, \"Bruno\")}: should return false");
  checkList(single, {{7, "Bruno"}}, "list_delete(&single, 12) with single holding {(7, \"Bruno\")}");
  ok = list_delete(&single, 7);
  EXPECT_TRUE(ok) << Utils::formatError("list_delete(&single, 7) with single holding {(7, \"Bruno\")}: should return true");
  checkList(single, {}, "list_delete(&single, 7) with single holding {(7, \"Bruno\")}");
  freeList(&single);

  // Empty list
  StudentList empty = makeList(NULL, NULL);
  ok = list_delete(&empty, 1);
  EXPECT_FALSE(ok) << Utils::formatError("list_delete(&empty, 1) with an empty list: should return false");
  checkList(empty, {}, "list_delete(&empty, 1) with an empty list");

  // Only the first student with the id is deleted
  Student *last = makeNode(5, "Lea", NULL);
  StudentList twice = makeList(makeNode(5, "Ines", makeNode(9, "Jules", last)), last);
  const std::string call = "list_delete(&twice, 5) with twice holding {(5, \"Ines\"), (9, \"Jules\"), (5, \"Lea\")}";
  ok = list_delete(&twice, 5);
  EXPECT_TRUE(ok) << Utils::formatError(call + ": should return true");
  checkList(twice, {{9, "Jules"}, {5, "Lea"}}, call);
  freeList(&twice);
}

TEST(ex_0275, StudentListDelete)
{
  // n = 0
  StudentList list = ex_0275_StudentListDelete(NULL, NULL, 0, 1, "Paul", 1);
  checkList(list, {}, "ex_0275_StudentListDelete(NULL, NULL, 0, 1, \"Paul\", 1)");
  freeList(&list);

  // Update of a node, deletion of the last node
  int ids1[] = {3, 8, 5};
  const char *names1[] = {"Emma", "Hugo", "Lina"};
  list = ex_0275_StudentListDelete(ids1, names1, 3, 8, "Hector", 5);
  checkList(list, {{3, "Emma"}, {8, "Hector"}},
            "ex_0275_StudentListDelete({3, 8, 5}, {\"Emma\", \"Hugo\", \"Lina\"}, 3, 8, \"Hector\", 5)");
  freeList(&list);

  // Duplicate id: the first student is updated, then deleted
  int ids2[] = {4, 9, 4, 15};
  const char *names2[] = {"Ana", "Ben", "Cleo", "Dan"};
  list = ex_0275_StudentListDelete(ids2, names2, 4, 4, "Anna", 4);
  checkList(list, {{9, "Ben"}, {4, "Cleo"}, {15, "Dan"}},
            "ex_0275_StudentListDelete({4, 9, 4, 15}, {\"Ana\", \"Ben\", \"Cleo\", \"Dan\"}, 4, 4, \"Anna\", 4)");
  freeList(&list);

  // Absent update id, deletion of the first node
  int ids3[] = {1, 2};
  const char *names3[] = {"Max", "Noe"};
  list = ex_0275_StudentListDelete(ids3, names3, 2, 6, "Paul", 1);
  checkList(list, {{2, "Noe"}}, "ex_0275_StudentListDelete({1, 2}, {\"Max\", \"Noe\"}, 2, 6, \"Paul\", 1)");
  freeList(&list);

  // Only the first n students are used, absent delete id
  list = ex_0275_StudentListDelete(ids1, names1, 2, 3, "Elsa", 5);
  checkList(list, {{3, "Elsa"}, {8, "Hugo"}},
            "ex_0275_StudentListDelete({3, 8, 5}, {\"Emma\", \"Hugo\", \"Lina\"}, 2, 3, \"Elsa\", 5)");
  freeList(&list);
}
