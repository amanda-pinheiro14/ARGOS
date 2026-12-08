<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0219 — Sort By Criterion

**Language:** C

**Difficulty:** 🟡 medium

**Tested skills:**
- function pointers

## Task

Implement two comparison functions for **`qsort`**, used to sort an array of
**`double`**:

- **`ex_0219_Ascending`** sorts in ascending order;
- **`ex_0219_Descending`** sorts in descending order.

Then implement **`ex_0219_SortByCriterion`** so that it sorts an array of
**`double`** in place with **`qsort`**, according to the comparison function it
receives.

## Signature

**`ex_0219_Ascending`** and **`ex_0219_Descending`** take two parameters **`a`**
and **`b`** of type pointer to constant **`void`** (each one points to a
**`double`**) and return an **`int`**: a negative value if the value pointed to by
**`a`** must come before the value pointed to by **`b`**, a positive value if it
must come after, and **`0`** if both values are equal.

**`ex_0219_SortByCriterion`** takes three parameters: **`array`** of type pointer
to **`double`**, **`size`** of type **`int`** (the number of elements of the
array), then **`compare`** of type pointer to a function that takes two pointers to
constant **`void`** and returns an **`int`**. It returns nothing.

## Examples

```c
double x = 1.25;
double y = 1.5;
```

| Call | Result |
|------|--------|
| **`ex_0219_Ascending(&x, &y)`** | negative |
| **`ex_0219_Ascending(&y, &x)`** | positive |
| **`ex_0219_Ascending(&x, &x)`** | **`0`** |
| **`ex_0219_Descending(&x, &y)`** | positive |
| **`ex_0219_Descending(&y, &x)`** | negative |
| **`ex_0219_Descending(&y, &y)`** | **`0`** |

```c
double array[] = {3.5, -1.25, 2.0, 0.5, 2.75};
ex_0219_SortByCriterion(array, 5, ex_0219_Ascending);
```

**`array`** is now **`{-1.25, 0.5, 2.0, 2.75, 3.5}`**.

```c
double array[] = {3.5, -1.25, 2.0, 0.5, 2.75};
ex_0219_SortByCriterion(array, 5, ex_0219_Descending);
```

**`array`** is now **`{3.5, 2.75, 2.0, 0.5, -1.25}`**.

```c
double array[] = {1.5, 1.75, 1.25, 1.5};
ex_0219_SortByCriterion(array, 4, ex_0219_Ascending);
```

**`array`** is now **`{1.25, 1.5, 1.5, 1.75}`**.

```c
double array[] = {4.0, 1.0};
ex_0219_SortByCriterion(array, 0, ex_0219_Ascending);
```

**`array`** is still **`{4.0, 1.0}`**.

## Constraints

- The sort is done by **`qsort`** of **`<stdlib.h>`**.
