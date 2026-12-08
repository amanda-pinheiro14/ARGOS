<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0217 — Map Function

**Language:** C

**Difficulty:** 🟡 medium

**Tested skills:**
- function pointers

## Task

Implement **`ex_0217_MapFunction`** so that it applies a function to every element
of an integer array: each element of **`destination`** receives the result of the
function applied to the element of **`source`** at the same index.

## Signature

**`ex_0217_MapFunction`** takes four parameters: **`source`** of type pointer to
constant **`int`**, **`destination`** of type pointer to **`int`**, **`size`** of
type **`int`** (the number of elements of both arrays), then **`f`** of type pointer
to a function that takes an **`int`** and returns an **`int`**. It returns nothing.

## Examples

With the following functions:

```c
int square(int x)
{
    return x * x;
}

int negate(int x)
{
    return -x;
}
```

```c
int source[] = {1, -2, 3, 4};
int destination[4];
ex_0217_MapFunction(source, destination, 4, square);
```

**`destination`** is now **`{1, 4, 9, 16}`** and **`source`** is still
**`{1, -2, 3, 4}`**.

```c
int source[] = {5, 0, -7};
int destination[3];
ex_0217_MapFunction(source, destination, 3, negate);
```

**`destination`** is now **`{-5, 0, 7}`**.

```c
int source[] = {8};
int destination[] = {42};
ex_0217_MapFunction(source, destination, 0, square);
```

**`destination`** is still **`{42}`**.
