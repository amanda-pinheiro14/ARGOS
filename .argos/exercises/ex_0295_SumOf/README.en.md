<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0295 — Sum Of

**Language:** C

**Difficulty:** 🟢 easy

**Tested skills:**
- variadic functions

## Task

Implement **`ex_0295_SumOf`** so that it returns the sum of a variable number of
integers passed after their count.

## Signature

**`ex_0295_SumOf`** takes a first parameter **`n`** of type **`int`** (the number
of values to add), followed by a variable number of arguments: the **`n`** values,
each of type **`int`**. It returns their sum as an **`int`**.

## Examples

```c
int sum = ex_0295_SumOf(3, 1, 2, 3);
```

**`sum`** is **`6`**.

```c
int sum = ex_0295_SumOf(5, 10, -4, 7, 0, -20);
```

**`sum`** is **`-7`**.

```c
int sum = ex_0295_SumOf(1, 42);
```

**`sum`** is **`42`**.

```c
int sum = ex_0295_SumOf(0);
```

**`sum`** is **`0`**.

## Constraints

- **`n`** is at least 0 and exactly **`n`** values follow it.
- Every partial sum and the sum fit in an **`int`**.
