<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0219 — Sort By Criterion

**Langage :** C

**Difficulté :** 🟡 moyen

**Compétences testées :**
- pointeurs de fonction

## Tâche

Implémentez deux fonctions de comparaison pour **`qsort`**, qui servent à trier un
tableau de **`double`** :

- **`ex_0219_Ascending`** trie dans l'ordre croissant ;
- **`ex_0219_Descending`** trie dans l'ordre décroissant.

Implémentez ensuite **`ex_0219_SortByCriterion`** pour qu'elle trie sur place un
tableau de **`double`** avec **`qsort`**, selon la fonction de comparaison qu'elle
reçoit.

## Signature

**`ex_0219_Ascending`** et **`ex_0219_Descending`** prennent deux paramètres
**`a`** et **`b`** de type pointeur sur un **`void`** constant (chacun pointe sur un
**`double`**) et retournent un **`int`** : une valeur négative si la valeur pointée
par **`a`** doit être placée avant la valeur pointée par **`b`**, une valeur
positive si elle doit être placée après, et **`0`** si les deux valeurs sont
égales.

**`ex_0219_SortByCriterion`** prend trois paramètres : **`array`** de type
pointeur sur un **`double`**, **`size`** de type **`int`** (le nombre d'éléments du
tableau), puis **`compare`** de type pointeur sur une fonction qui prend deux
pointeurs sur un **`void`** constant et retourne un **`int`**. Elle ne retourne
rien.

## Exemples

```c
double x = 1.25;
double y = 1.5;
```

| Appel | Résultat |
|-------|----------|
| **`ex_0219_Ascending(&x, &y)`** | négatif |
| **`ex_0219_Ascending(&y, &x)`** | positif |
| **`ex_0219_Ascending(&x, &x)`** | **`0`** |
| **`ex_0219_Descending(&x, &y)`** | positif |
| **`ex_0219_Descending(&y, &x)`** | négatif |
| **`ex_0219_Descending(&y, &y)`** | **`0`** |

```c
double array[] = {3.5, -1.25, 2.0, 0.5, 2.75};
ex_0219_SortByCriterion(array, 5, ex_0219_Ascending);
```

**`array`** vaut maintenant **`{-1.25, 0.5, 2.0, 2.75, 3.5}`**.

```c
double array[] = {3.5, -1.25, 2.0, 0.5, 2.75};
ex_0219_SortByCriterion(array, 5, ex_0219_Descending);
```

**`array`** vaut maintenant **`{3.5, 2.75, 2.0, 0.5, -1.25}`**.

```c
double array[] = {1.5, 1.75, 1.25, 1.5};
ex_0219_SortByCriterion(array, 4, ex_0219_Ascending);
```

**`array`** vaut maintenant **`{1.25, 1.5, 1.5, 1.75}`**.

```c
double array[] = {4.0, 1.0};
ex_0219_SortByCriterion(array, 0, ex_0219_Ascending);
```

**`array`** vaut toujours **`{4.0, 1.0}`**.

## Contraintes

- Le tri est fait par **`qsort`** de **`<stdlib.h>`**.
