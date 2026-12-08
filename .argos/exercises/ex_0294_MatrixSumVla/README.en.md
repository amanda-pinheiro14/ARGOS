<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0294 — Matrix Sum Vla

**Language:** C

**Difficulty:** 🟡 medium

**Tested skills:**
- 2D arrays as parameters

> [!WARNING]
> Variable-length arrays (VLA) do not compile with MSVC: compile this exercise
> with **`gcc`**.

## Task

Implement **`ex_0294_MatrixSumVla`** so that it returns the sum of the elements of
an integer matrix of any size, received as a variable-length array.

## Signature

**`ex_0294_MatrixSumVla`** takes three parameters, in this order:
**`nb_rows`** of type **`int`** (the number of rows), **`nb_cols`** of type
**`int`** (the number of columns), and **`m`**, a two-dimensional array of
**`int`** of **`nb_rows`** rows and **`nb_cols`** columns (not modified), declared
as a variable-length array whose dimensions are **`nb_rows`** and **`nb_cols`**.
It returns the sum of the elements as an **`int`**.

## Examples

```c
int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
int sum = ex_0294_MatrixSumVla(2, 3, m);
```

**`sum`** is **`21`**.

```c
int m[3][2] = {{1, -2}, {3, -4}, {5, -6}};
int sum = ex_0294_MatrixSumVla(3, 2, m);
```

**`sum`** is **`-3`**.

```c
int m[1][4] = {{10, 20, 30, 40}};
int sum = ex_0294_MatrixSumVla(1, 4, m);
```

**`sum`** is **`100`**.

```c
int m[4][1] = {{7}, {-1}, {0}, {2}};
int sum = ex_0294_MatrixSumVla(4, 1, m);
```

**`sum`** is **`8`**.

```c
int m[1][1] = {{42}};
int sum = ex_0294_MatrixSumVla(1, 1, m);
```

**`sum`** is **`42`**.

## Constraints

- **`nb_rows`** and **`nb_cols`** are at least 1.
- Every partial sum and the sum fit in an **`int`**.
