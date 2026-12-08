<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0142 — Matrix Add

**Language:** C

**Difficulty:** 🟢 easy

**Tested skills:**
- 2D arrays / matrices
- 2D arrays as parameters

## Task

Implement **`ex_0142_MatrixAdd`** so that it adds two integer matrices and
stores the result in a third matrix. The three matrices have **`NB_COLS`**
columns, a constant defined in **`ex_0142_MatrixAdd.h`**; their number of rows
is passed as a parameter.

## Signature

**`ex_0142_MatrixAdd`** takes the two matrices to add, then the result matrix
(all three are 2D arrays of **`int`** with **`NB_COLS`** columns), then their
number of rows **`nbRows`** (**`int`**), in this order, and returns nothing
(**`void`**).

## Examples

With **`NB_COLS`** equal to **`3`** and the following matrices:

```c
int a[][NB_COLS] = {{1, 2, 3}, {4, 5, 6}};
int b[][NB_COLS] = {{10, -2, 0}, {-4, 7, 1}};
int result[2][NB_COLS];
```

after **`ex_0142_MatrixAdd(a, b, result, 2)`**, **`result`** contains
**`{{11, 0, 3}, {0, 12, 7}}`**, and **`a`** and **`b`** are unchanged.

## Constraints

- **`nbRows`** is at least 1 and the three matrices have **`nbRows`** rows.
- Every sum fits in an **`int`**.
