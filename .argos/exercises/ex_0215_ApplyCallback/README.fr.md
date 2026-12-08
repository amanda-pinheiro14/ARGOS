<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0215 — Apply Callback

**Langage :** C

**Difficulté :** 🟡 moyen

**Compétences testées :**
- pointeurs de fonction

## Tâche

Implémentez **`ex_0215_ApplyCallback`** pour qu'elle parcoure une liste de codes
d'événements et déclenche un callback, le gestionnaire, pour chaque événement qui
correspond à un code donné.

## Signature

**`ex_0215_ApplyCallback`** prend quatre paramètres :

- **`events`**, un pointeur sur le premier élément d'un tableau de **`int`** (non
  modifié) : les codes des événements ;
- **`count`** de type **`int`**, le nombre d'événements du tableau ;
- **`code`** de type **`int`**, le code d'événement auquel réagir ;
- **`handler`**, un pointeur sur une fonction qui prend un **`int`** et ne
  retourne rien.

Pour chaque événement égal à **`code`**, dans l'ordre du tableau, la fonction
appelle **`handler`** une fois, en lui passant la position (l'indice) de cet
événement. Elle retourne le nombre d'appels effectués, sous forme d'un **`int`**.

## Exemples

Les exemples utilisent ce gestionnaire :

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

Le programme affiche :

```
event at 0
event at 2
event at 4
```

**`calls`** vaut **`3`**.

```c
int events[] = {7, -2, 5, -2};
int calls = ex_0215_ApplyCallback(events, 4, -2, print_position);
```

Le programme affiche :

```
event at 1
event at 3
```

**`calls`** vaut **`2`**.

```c
int events[] = {1, 2, 4};
int calls = ex_0215_ApplyCallback(events, 3, 9, print_position);
```

Le programme n'affiche rien et **`calls`** vaut **`0`**.

```c
int events[] = {5, 5, 5};
int calls = ex_0215_ApplyCallback(events, 3, 5, NULL);
```

Le programme n'affiche rien et **`calls`** vaut **`0`**.

## Contraintes

- **`count`** vaut au moins 0 et **`events`** a au moins **`count`** éléments.
