<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0265 — Temperature List Create

**Language:** C

**Difficulty:** 🟡 medium

**Tested skills:**
- linked lists
- structures (struct)
- pointers to structures
- dynamic allocation
- typedef / enum / union

## Task

Implement a linked list of temperatures, in **`ex_0265_TemperatureListCreate.h`**
and **`ex_0265_TemperatureListCreate.c`**:

1. Define the **`Temperature`** type, a node of the list: a structure with tag
   **`temperature`** and two members, **`celsius`** of type **`double`** and
   **`ptr_next`** of type pointer to **`struct temperature`** (the next node, or
   **`NULL`** for the last node).
2. Define the **`TemperatureList`** type: a structure with tag
   **`temperature_list`** and one member, **`ptr_first`** of type pointer to
   **`Temperature`** (the first node, or **`NULL`** if the list is empty).
3. **`list_create`** returns an empty list.
4. **`list_append_front`** allocates a new node holding **`celsius`** and inserts
   it at the front of the list, whether the list is empty or not. It returns
   **`true`** on success. If the allocation fails, the list is left unchanged and
   the function returns **`false`**.
5. **`ex_0265_TemperatureListCreate`** creates a list with **`list_create`**, adds
   the **`n`** values of the array **`values`** to it, from the first to the last,
   with **`list_append_front`**, and returns the list. If **`list_append_front`**
   fails, the function stops adding values and returns the list built so far.

## Signature

- **`list_create`** takes no parameter and returns a **`TemperatureList`**.
- **`list_append_front`** takes two parameters: **`list`** of type pointer to a
  **`TemperatureList`**, and **`celsius`** of type **`double`** (the value of the
  new node). It returns a **`bool`**.
- **`ex_0265_TemperatureListCreate`** takes two parameters: **`values`** of type
  array of constant **`double`**, and **`n`** of type **`int`** (the number of
  values). It returns a **`TemperatureList`**.

## Examples

```c
TemperatureList list = list_create();
```

**`list.ptr_first`** is **`NULL`**.

```c
bool ok = list_append_front(&list, 21.5);
```

**`ok`** is **`true`** and the list holds **`21.5`**: **`list.ptr_first->celsius`**
is **`21.5`** and **`list.ptr_first->ptr_next`** is **`NULL`**.

```c
ok = list_append_front(&list, -3.0);
```

**`ok`** is **`true`** and the list holds, from the first node to the last,
**`-3.0, 21.5`**.

```c
double values[] = {12.5, -4.0, 30.25};
TemperatureList list = ex_0265_TemperatureListCreate(values, 3);
```

The list holds, from the first node to the last, **`30.25, -4.0, 12.5`**: the
values are in the reverse order of the array.

```c
double values[] = {7.0};
TemperatureList list = ex_0265_TemperatureListCreate(values, 1);
```

The list holds **`7.0`**.

```c
TemperatureList list = ex_0265_TemperatureListCreate(NULL, 0);
```

**`list.ptr_first`** is **`NULL`**.

## Constraints

- The types, their members and the functions have exactly the names given above.
- **`calloc`** is not allowed: every allocation uses **`malloc`**.
- **`list`** is never **`NULL`**, and **`n`** is never negative.
- The caller frees the nodes of the list with **`free`** when the list is no longer
  used.
