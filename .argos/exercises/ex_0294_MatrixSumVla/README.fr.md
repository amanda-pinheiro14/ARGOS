<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0294 — Matrix Sum Vla

**Langage :** C

**Difficulté :** 🟡 moyen

**Compétences testées :**
- tableaux 2D en paramètre

> [!WARNING]
> Les tableaux de longueur variable (VLA) ne compilent pas avec MSVC : compilez
> cet exercice avec **`gcc`**.

## Tâche

Implémentez **`ex_0294_MatrixSumVla`** pour qu'elle retourne la somme des éléments
d'une matrice d'entiers de taille quelconque, reçue sous forme de tableau de
longueur variable.

## Signature

**`ex_0294_MatrixSumVla`** prend trois paramètres, dans cet ordre :
**`nb_rows`** de type **`int`** (le nombre de lignes), **`nb_cols`** de type
**`int`** (le nombre de colonnes), et **`m`**, un tableau à deux dimensions de
**`int`** de **`nb_rows`** lignes et **`nb_cols`** colonnes (non modifié), déclaré
comme tableau de longueur variable dont les dimensions sont **`nb_rows`** et
**`nb_cols`**. Elle retourne la somme des éléments sous forme d'un **`int`**.

## Exemples

```c
int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
int sum = ex_0294_MatrixSumVla(2, 3, m);
```

**`sum`** vaut **`21`**.

```c
int m[3][2] = {{1, -2}, {3, -4}, {5, -6}};
int sum = ex_0294_MatrixSumVla(3, 2, m);
```

**`sum`** vaut **`-3`**.

```c
int m[1][4] = {{10, 20, 30, 40}};
int sum = ex_0294_MatrixSumVla(1, 4, m);
```

**`sum`** vaut **`100`**.

```c
int m[4][1] = {{7}, {-1}, {0}, {2}};
int sum = ex_0294_MatrixSumVla(4, 1, m);
```

**`sum`** vaut **`8`**.

```c
int m[1][1] = {{42}};
int sum = ex_0294_MatrixSumVla(1, 1, m);
```

**`sum`** vaut **`42`**.

## Contraintes

- **`nb_rows`** et **`nb_cols`** valent au moins 1.
- Chaque somme partielle et la somme tiennent dans un **`int`**.
