<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0266 — Grade List Update

**Language:** C

**Difficulty:** 🟡 medium

**Tested skills:**
- linked lists
- structures (struct)
- pointers to structures
- dynamic allocation
- typedef / enum / union
- while loop

## Task

Implement a linked list of grades, in **`ex_0266_GradeListUpdate.h`** and
**`ex_0266_GradeListUpdate.c`**:

1. Define the **`Grade`** type, a node of the list: a structure with tag
   **`grade`** and three members, **`exam_id`** of type **`int`**, **`value`** of
   type **`double`** and **`ptr_next`** of type pointer to **`struct grade`** (the
   next node, or **`NULL`** for the last node).
2. Define the **`GradeList`** type: a structure with tag **`grade_list`** and one
   member, **`ptr_first`** of type pointer to **`Grade`** (the first node, or
   **`NULL`** if the list is empty).
3. **`list_create`** returns an empty list.
4. **`list_append_front`** allocates a new node holding **`exam_id`** and
   **`value`** and inserts it at the front of the list, whether the list is empty
   or not. It returns **`true`** on success. If the allocation fails, the list is
   left unchanged and the function returns **`false`**.
5. **`list_update`** replaces with **`new_value`** the grade of the first node, from
   the front of the list, whose **`exam_id`** is **`exam_id`**, and returns
   **`true`**. If no node has this **`exam_id`**, the list is left unchanged and the
   function returns **`false`**.
6. **`ex_0266_GradeListUpdate`** creates a list with **`list_create`**, adds to it
   the **`n`** grades given by the arrays **`exam_ids`** and **`values`** (grade
   **`i`** has the exam id **`exam_ids[i]`** and the value **`values[i]`**), from the
   first to the last, with **`list_append_front`**, then updates the grade of
   **`exam_id`** to **`new_value`** with **`list_update`**, and returns the list. If
   **`list_append_front`** fails, the function stops adding grades, updates the
   list built so far and returns it.

## Signature

- **`list_create`** takes no parameter and returns a **`GradeList`**.
- **`list_append_front`** takes three parameters: **`list`** of type pointer to a
  **`GradeList`**, **`exam_id`** of type **`int`** and **`value`** of type
  **`double`** (the exam id and the grade of the new node). It returns a
  **`bool`**.
- **`list_update`** takes three parameters: **`list`** of type pointer to a
  **`GradeList`**, **`exam_id`** of type **`int`** (the exam id to look for) and
  **`new_value`** of type **`double`** (the new grade). It returns a **`bool`**.
- **`ex_0266_GradeListUpdate`** takes five parameters: **`exam_ids`** of type
  array of constant **`int`**, **`values`** of type array of constant
  **`double`**, **`n`** of type **`int`** (the number of grades), **`exam_id`** of
  type **`int`** and **`new_value`** of type **`double`**. It returns a
  **`GradeList`**.

## Examples

```c
GradeList list = list_create();
```

**`list.ptr_first`** is **`NULL`**.

```c
bool ok = list_append_front(&list, 1, 4.5);
```

**`ok`** is **`true`** and the list holds one node: **`list.ptr_first->exam_id`**
is **`1`**, **`list.ptr_first->value`** is **`4.5`** and
**`list.ptr_first->ptr_next`** is **`NULL`**.

```c
ok = list_append_front(&list, 2, 3.0);
ok = list_append_front(&list, 3, 5.5);
```

**`ok`** is **`true`** and the list holds, from the first node to the last, the
pairs (exam id, grade) **`(3, 5.5), (2, 3.0), (1, 4.5)`**.

```c
ok = list_update(&list, 2, 4.0);
```

**`ok`** is **`true`** and the list holds **`(3, 5.5), (2, 4.0), (1, 4.5)`**.

```c
ok = list_update(&list, 7, 6.0);
```

**`ok`** is **`false`** and the list is unchanged:
**`(3, 5.5), (2, 4.0), (1, 4.5)`**.

```c
GradeList empty = list_create();
ok = list_update(&empty, 1, 6.0);
```

**`ok`** is **`false`** and **`empty.ptr_first`** is **`NULL`**.

```c
int exam_ids[] = {10, 20, 30};
double values[] = {3.5, 4.0, 5.0};
GradeList list = ex_0266_GradeListUpdate(exam_ids, values, 3, 10, 6.0);
```

The list holds, from the first node to the last,
**`(30, 5.0), (20, 4.0), (10, 6.0)`**.

```c
int exam_ids[] = {1, 2, 1};
double values[] = {2.0, 3.0, 4.0};
GradeList list = ex_0266_GradeListUpdate(exam_ids, values, 3, 1, 5.5);
```

The list holds **`(1, 5.5), (2, 3.0), (1, 2.0)`**: only the first node with exam
id **`1`** is updated.

```c
int exam_ids[] = {1, 2};
double values[] = {4.5, 3.0};
GradeList list = ex_0266_GradeListUpdate(exam_ids, values, 2, 5, 6.0);
```

The list holds **`(2, 3.0), (1, 4.5)`**.

```c
GradeList list = ex_0266_GradeListUpdate(NULL, NULL, 0, 1, 6.0);
```

**`list.ptr_first`** is **`NULL`**.

## Constraints

- The types, their members and the functions have exactly the names given above.
- **`calloc`** is not allowed: every allocation uses **`malloc`**.
- **`list`** is never **`NULL`**, and **`n`** is never negative.
- The caller frees the nodes of the list with **`free`** when the list is no longer
  used.
