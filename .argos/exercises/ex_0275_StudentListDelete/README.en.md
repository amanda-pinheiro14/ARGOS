<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0275 — Student List Delete

**Language:** C

**Difficulty:** 🔴 hard

**Tested skills:**
- linked lists
- structures (struct)
- pointers to structures
- dynamic allocation
- typedef / enum / union
- strings

## Task

Implement a linked list of students, in **`ex_0275_StudentListDelete.h`** and
**`ex_0275_StudentListDelete.c`**:

1. Define the **`Student`** type, a node of the list: a structure with tag
   **`student`** and three members, **`id`** of type **`int`**, **`name`** of type
   array of 20 **`char`**, and **`ptr_next`** of type pointer to
   **`struct student`** (the next node, or **`NULL`** for the last node).
2. Define the **`StudentList`** type: a structure with tag **`student_list`** and
   two members, **`ptr_first`** and **`ptr_last`**, of type pointer to
   **`Student`** (the first and the last node, both **`NULL`** if the list is
   empty).
3. **`list_create`** returns an empty list.
4. **`list_append_back`** allocates a new node holding **`id`** and a copy of
   **`name`**, and inserts it at the end of the list, whether the list is empty or
   not. It returns **`true`** on success. If the allocation fails, the list is left
   unchanged and the function returns **`false`**.
5. **`list_update`** replaces the name of the first student whose id is **`id`**
   with a copy of **`new_name`** and returns **`true`**. If no student has this id,
   the list is left unchanged and the function returns **`false`**.
6. **`list_delete`** removes from the list the first student whose id is **`id`**,
   frees its node and returns **`true`**. If no student has this id, the list is
   left unchanged and the function returns **`false`**.
7. **`ex_0275_StudentListDelete`** creates a list with **`list_create`**, adds to
   it, with **`list_append_back`**, the **`n`** students whose ids are in
   **`ids`** and whose names are in **`names`**, from the first to the last of the
   arrays, then updates the student **`update_id`** with **`new_name`** using
   **`list_update`**, deletes the student **`delete_id`** using **`list_delete`**,
   and returns the list. If **`list_append_back`** fails, the function stops adding
   students and goes on with the list built so far.

## Signature

- **`list_create`** takes no parameter and returns a **`StudentList`**.
- **`list_append_back`** takes three parameters: **`list`** of type pointer to a
  **`StudentList`**, **`id`** of type **`int`**, and **`name`** of type pointer to
  constant **`char`** (the name of the new student). It returns a **`bool`**.
- **`list_update`** takes three parameters: **`list`** of type pointer to a
  **`StudentList`**, **`id`** of type **`int`** (the id searched for), and
  **`new_name`** of type pointer to constant **`char`**. It returns a **`bool`**.
- **`list_delete`** takes two parameters: **`list`** of type pointer to a
  **`StudentList`**, and **`id`** of type **`int`** (the id searched for). It
  returns a **`bool`**.
- **`ex_0275_StudentListDelete`** takes six parameters: **`ids`** of type array of
  constant **`int`**, **`names`** of type array of pointers to constant **`char`**,
  **`n`** of type **`int`** (the number of students), **`update_id`** of type
  **`int`**, **`new_name`** of type pointer to constant **`char`**, and
  **`delete_id`** of type **`int`**. It returns a **`StudentList`**.

## Examples

```c
StudentList list = list_create();
```

**`list.ptr_first`** and **`list.ptr_last`** are **`NULL`**.

```c
bool ok = list_append_back(&list, 12, "Alice");
```

**`ok`** is **`true`** and the list holds **`(12, "Alice")`**: **`list.ptr_first`**
and **`list.ptr_last`** point to this node, and its **`ptr_next`** is **`NULL`**.

```c
ok = list_append_back(&list, 7, "Bob");
ok = list_append_back(&list, 31, "Chloe");
```

**`ok`** is **`true`** and the list holds, from the first node to the last,
**`(12, "Alice"), (7, "Bob"), (31, "Chloe")`**: **`list.ptr_last`** points to the
node **`(31, "Chloe")`**.

```c
ok = list_update(&list, 7, "Bruno");
```

**`ok`** is **`true`** and the list holds
**`(12, "Alice"), (7, "Bruno"), (31, "Chloe")`**.

```c
ok = list_update(&list, 99, "Zoe");
```

**`ok`** is **`false`** and the list is unchanged.

```c
ok = list_delete(&list, 31);
```

**`ok`** is **`true`** and the list holds **`(12, "Alice"), (7, "Bruno")`**:
**`list.ptr_last`** points to the node **`(7, "Bruno")`**.

```c
ok = list_delete(&list, 12);
```

**`ok`** is **`true`** and the list holds **`(7, "Bruno")`**: **`list.ptr_first`**
and **`list.ptr_last`** point to this node.

```c
ok = list_delete(&list, 12);
```

**`ok`** is **`false`** and the list is unchanged.

```c
ok = list_delete(&list, 7);
```

**`ok`** is **`true`** and the list is empty: **`list.ptr_first`** and
**`list.ptr_last`** are **`NULL`**.

```c
int ids[] = {3, 8, 5};
const char *names[] = {"Emma", "Hugo", "Lina"};
StudentList list = ex_0275_StudentListDelete(ids, names, 3, 8, "Hector", 5);
```

The list holds, from the first node to the last, **`(3, "Emma"), (8, "Hector")`**:
**`list.ptr_last`** points to the node **`(8, "Hector")`**.

```c
int ids[] = {4, 9, 4, 15};
const char *names[] = {"Ana", "Ben", "Cleo", "Dan"};
StudentList list = ex_0275_StudentListDelete(ids, names, 4, 4, "Anna", 4);
```

The list holds **`(9, "Ben"), (4, "Cleo"), (15, "Dan")`**.

```c
int ids[] = {1, 2};
const char *names[] = {"Max", "Noe"};
StudentList list = ex_0275_StudentListDelete(ids, names, 2, 6, "Paul", 1);
```

The list holds **`(2, "Noe")`**.

```c
StudentList list = ex_0275_StudentListDelete(NULL, NULL, 0, 1, "Paul", 1);
```

**`list.ptr_first`** and **`list.ptr_last`** are **`NULL`**.

## Constraints

- The types, their members and the functions have exactly the names given above.
- **`calloc`** is not allowed: every allocation uses **`malloc`**.
- **`list`** is never **`NULL`**, **`n`** is never negative, and every name has
  fewer than 20 characters.
- The caller frees the nodes of the list with **`free`** when the list is no longer
  used.
