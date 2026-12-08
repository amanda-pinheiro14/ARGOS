<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0036 — Functions Pointers

**Langage :** C

**Difficulté :** 🔴 difficile

**Compétences testées :**
- pointeurs de fonction

## Tâche

Implémentez **`ex_0036_FunctionsPointers`** pour qu'elle applique une fonction à
chaque élément d'un tableau de **`double`**, sur place : chaque élément est remplacé
par le résultat de la fonction appliquée à cet élément.

## Signature

**`ex_0036_FunctionsPointers`** prend trois paramètres : **`array`** de type pointeur
sur un **`double`**, **`size`** de type **`int`** (le nombre d'éléments de
**`array`**), puis **`f`** de type pointeur sur une fonction qui prend un
**`double`** et retourne un **`double`**. Elle ne retourne rien.

## Exemples

Avec les fonctions suivantes :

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

**`array`** vaut maintenant **`{0.5, -1.5, 2.25}`**.

```c
double array[] = {-1.0, 0.0, 2.5, 9.0};
ex_0036_FunctionsPointers(array, 4, add_one);
```

**`array`** vaut maintenant **`{0.0, 1.0, 3.5, 10.0}`**.

```c
double array[] = {8.0, 6.0};
ex_0036_FunctionsPointers(array, 1, half);
```

**`array`** vaut maintenant **`{4.0, 6.0}`** : seuls les **`size`** premiers éléments
changent.

```c
double array[] = {7.0};
ex_0036_FunctionsPointers(array, 0, add_one);
```

**`array`** vaut toujours **`{7.0}`**.
