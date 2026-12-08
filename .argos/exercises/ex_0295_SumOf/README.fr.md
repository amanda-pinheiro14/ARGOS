<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0295 — Sum Of

**Langage :** C

**Difficulté :** 🟢 facile

**Compétences testées :**
- fonctions variadiques

## Tâche

Implémentez **`ex_0295_SumOf`** pour qu'elle retourne la somme d'un nombre variable
d'entiers passés après leur nombre.

## Signature

**`ex_0295_SumOf`** prend un premier paramètre **`n`** de type **`int`** (le nombre
de valeurs à additionner), suivi d'un nombre variable d'arguments : les **`n`**
valeurs, chacune de type **`int`**. Elle retourne leur somme sous forme d'un
**`int`**.

## Exemples

```c
int sum = ex_0295_SumOf(3, 1, 2, 3);
```

**`sum`** vaut **`6`**.

```c
int sum = ex_0295_SumOf(5, 10, -4, 7, 0, -20);
```

**`sum`** vaut **`-7`**.

```c
int sum = ex_0295_SumOf(1, 42);
```

**`sum`** vaut **`42`**.

```c
int sum = ex_0295_SumOf(0);
```

**`sum`** vaut **`0`**.

## Contraintes

- **`n`** vaut au moins 0 et exactement **`n`** valeurs le suivent.
- Chaque somme partielle et la somme tiennent dans un **`int`**.
