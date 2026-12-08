<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0036 — Functions Pointers

**Language:** C

**Difficulty:** 🔴 hard

**Tested skills:**
- function pointers

## Task

Implement **`ex_0036_FunctionsPointers`** so that it applies a function to every
element of an array of **`double`**, in place: each element is replaced by the result
of the function applied to it.

## Signature

**`ex_0036_FunctionsPointers`** takes three parameters: **`array`** of type pointer to
**`double`**, **`size`** of type **`int`** (the number of elements of **`array`**),
then **`f`** of type pointer to a function that takes a **`double`** and returns a
**`double`**. It returns nothing.

## Examples

With the following functions:

```c
double half(double x)
{
    return x / 2.0;
}

double add_one(double x)
{
    return x + 1.0;
}
```

```c
double array[] = {1.0, -3.0, 4.5};
ex_0036_FunctionsPointers(array, 3, half);
```

**`array`** is now **`{0.5, -1.5, 2.25}`**.

```c
double array[] = {-1.0, 0.0, 2.5, 9.0};
ex_0036_FunctionsPointers(array, 4, add_one);
```

**`array`** is now **`{0.0, 1.0, 3.5, 10.0}`**.

```c
double array[] = {8.0, 6.0};
ex_0036_FunctionsPointers(array, 1, half);
```

**`array`** is now **`{4.0, 6.0}`**: only the first **`size`** elements change.

```c
double array[] = {7.0};
ex_0036_FunctionsPointers(array, 0, add_one);
```

**`array`** is still **`{7.0}`**.
