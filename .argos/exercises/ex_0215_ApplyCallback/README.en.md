<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0215 — Apply Callback

**Language:** C

**Difficulty:** 🟡 medium

**Tested skills:**
- function pointers

## Task

Implement **`ex_0215_ApplyCallback`** so that it scans a list of event codes and
triggers a callback, the handler, for every event that matches a given code.

## Signature

**`ex_0215_ApplyCallback`** takes four parameters:

- **`events`**, a pointer to the first element of an array of **`int`** (not
  modified): the event codes;
- **`count`** of type **`int`**, the number of events in the array;
- **`code`** of type **`int`**, the event code to react to;
- **`handler`**, a pointer to a function that takes an **`int`** and returns
  nothing.

For each event equal to **`code`**, in the order of the array, the function calls
**`handler`** once, passing it the position (index) of that event. It returns the
number of calls made, as an **`int`**.

## Examples

The examples use this handler:

```c
void print_position(int position)
{
  printf("event at %d\n", position);
}
```

```c
int events[] = {3, 1, 3, 2, 3};
int calls = ex_0215_ApplyCallback(events, 5, 3, print_position);
```

The program prints:

```
event at 0
event at 2
event at 4
```

**`calls`** is **`3`**.

```c
int events[] = {7, -2, 5, -2};
int calls = ex_0215_ApplyCallback(events, 4, -2, print_position);
```

The program prints:

```
event at 1
event at 3
```

**`calls`** is **`2`**.

```c
int events[] = {1, 2, 4};
int calls = ex_0215_ApplyCallback(events, 3, 9, print_position);
```

The program prints nothing and **`calls`** is **`0`**.

```c
int events[] = {5, 5, 5};
int calls = ex_0215_ApplyCallback(events, 3, 5, NULL);
```

The program prints nothing and **`calls`** is **`0`**.

## Constraints

- **`count`** is at least 0 and **`events`** has at least **`count`** elements.
