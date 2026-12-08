<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0217 — Map Function

**Langage :** C

**Difficulté :** 🟡 moyen

**Compétences testées :**
- pointeurs de fonction

## Tâche

Implémentez **`ex_0217_MapFunction`** pour qu'elle applique une fonction à chaque
élément d'un tableau d'entiers : chaque élément de **`destination`** reçoit le
résultat de la fonction appliquée à l'élément de **`source`** de même indice.

## Signature

**`ex_0217_MapFunction`** prend quatre paramètres : **`source`** de type pointeur
sur un **`int`** constant, **`destination`** de type pointeur sur un **`int`**,
**`size`** de type **`int`** (le nombre d'éléments des deux tableaux), puis **`f`**
de type pointeur sur une fonction qui prend un **`int`** et retourne un **`int`**.
Elle ne retourne rien.

## Exemples

Avec les fonctions suivantes :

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

**`destination`** vaut maintenant **`{1, 4, 9, 16}`** et **`source`** vaut
toujours **`{1, -2, 3, 4}`**.

```c
int source[] = {5, 0, -7};
int destination[3];
ex_0217_MapFunction(source, destination, 3, negate);
```

**`destination`** vaut maintenant **`{-5, 0, 7}`**.

```c
int source[] = {8};
int destination[] = {42};
ex_0217_MapFunction(source, destination, 0, square);
```

**`destination`** vaut toujours **`{42}`**.
