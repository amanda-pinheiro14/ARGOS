<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0266 — Grade List Update

**Langage :** C

**Difficulté :** 🟡 moyen

**Compétences testées :**
- listes chaînées
- structures (struct)
- pointeurs sur structures
- allocation dynamique
- typedef / enum / union
- boucle while

## Tâche

Implémentez une liste chaînée de notes, dans **`ex_0266_GradeListUpdate.h`** et
**`ex_0266_GradeListUpdate.c`** :

1. Définissez le type **`Grade`**, un nœud de la liste : une structure de tag
   **`grade`** à trois membres, **`exam_id`** de type **`int`**, **`value`** de
   type **`double`** et **`ptr_next`** de type pointeur sur une **`struct grade`**
   (le nœud suivant, ou **`NULL`** pour le dernier nœud).
2. Définissez le type **`GradeList`** : une structure de tag **`grade_list`** à un
   membre, **`ptr_first`** de type pointeur sur un **`Grade`** (le premier nœud, ou
   **`NULL`** si la liste est vide).
3. **`list_create`** retourne une liste vide.
4. **`list_append_front`** alloue un nouveau nœud contenant **`exam_id`** et
   **`value`** et l'insère en tête de la liste, que la liste soit vide ou non. Elle
   retourne **`true`** en cas de succès. Si l'allocation échoue, la liste reste
   inchangée et la fonction retourne **`false`**.
5. **`list_update`** remplace par **`new_value`** la note du premier nœud, depuis la
   tête de la liste, dont l'**`exam_id`** vaut **`exam_id`**, et retourne
   **`true`**. Si aucun nœud n'a cet **`exam_id`**, la liste reste inchangée et la
   fonction retourne **`false`**.
6. **`ex_0266_GradeListUpdate`** crée une liste avec **`list_create`**, y ajoute
   les **`n`** notes données par les tableaux **`exam_ids`** et **`values`** (la
   note **`i`** a l'identifiant d'examen **`exam_ids[i]`** et la valeur
   **`values[i]`**), de la première à la dernière, avec **`list_append_front`**,
   puis met à jour la note de **`exam_id`** à **`new_value`** avec
   **`list_update`**, et retourne la liste. Si **`list_append_front`** échoue, la
   fonction arrête d'ajouter des notes, met à jour la liste construite jusque-là et
   la retourne.

## Signature

- **`list_create`** ne prend aucun paramètre et retourne une **`GradeList`**.
- **`list_append_front`** prend trois paramètres : **`list`** de type pointeur sur
  une **`GradeList`**, **`exam_id`** de type **`int`** et **`value`** de type
  **`double`** (l'identifiant d'examen et la note du nouveau nœud). Elle retourne
  un **`bool`**.
- **`list_update`** prend trois paramètres : **`list`** de type pointeur sur une
  **`GradeList`**, **`exam_id`** de type **`int`** (l'identifiant d'examen
  recherché) et **`new_value`** de type **`double`** (la nouvelle note). Elle
  retourne un **`bool`**.
- **`ex_0266_GradeListUpdate`** prend cinq paramètres : **`exam_ids`** de type
  tableau d'**`int`** constants, **`values`** de type tableau de **`double`**
  constants, **`n`** de type **`int`** (le nombre de notes), **`exam_id`** de type
  **`int`** et **`new_value`** de type **`double`**. Elle retourne une
  **`GradeList`**.

## Exemples

```c
GradeList list = list_create();
```

**`list.ptr_first`** vaut **`NULL`**.

```c
bool ok = list_append_front(&list, 1, 4.5);
```

**`ok`** vaut **`true`** et la liste contient un nœud :
**`list.ptr_first->exam_id`** vaut **`1`**, **`list.ptr_first->value`** vaut
**`4.5`** et **`list.ptr_first->ptr_next`** vaut **`NULL`**.

```c
ok = list_append_front(&list, 2, 3.0);
ok = list_append_front(&list, 3, 5.5);
```

**`ok`** vaut **`true`** et la liste contient, du premier nœud au dernier, les
paires (identifiant d'examen, note) **`(3, 5.5), (2, 3.0), (1, 4.5)`**.

```c
ok = list_update(&list, 2, 4.0);
```

**`ok`** vaut **`true`** et la liste contient **`(3, 5.5), (2, 4.0), (1, 4.5)`**.

```c
ok = list_update(&list, 7, 6.0);
```

**`ok`** vaut **`false`** et la liste est inchangée :
**`(3, 5.5), (2, 4.0), (1, 4.5)`**.

```c
GradeList empty = list_create();
ok = list_update(&empty, 1, 6.0);
```

**`ok`** vaut **`false`** et **`empty.ptr_first`** vaut **`NULL`**.

```c
int exam_ids[] = {10, 20, 30};
double values[] = {3.5, 4.0, 5.0};
GradeList list = ex_0266_GradeListUpdate(exam_ids, values, 3, 10, 6.0);
```

La liste contient, du premier nœud au dernier,
**`(30, 5.0), (20, 4.0), (10, 6.0)`**.

```c
int exam_ids[] = {1, 2, 1};
double values[] = {2.0, 3.0, 4.0};
GradeList list = ex_0266_GradeListUpdate(exam_ids, values, 3, 1, 5.5);
```

La liste contient **`(1, 5.5), (2, 3.0), (1, 2.0)`** : seul le premier nœud
d'identifiant d'examen **`1`** est mis à jour.

```c
int exam_ids[] = {1, 2};
double values[] = {4.5, 3.0};
GradeList list = ex_0266_GradeListUpdate(exam_ids, values, 2, 5, 6.0);
```

La liste contient **`(2, 3.0), (1, 4.5)`**.

```c
GradeList list = ex_0266_GradeListUpdate(NULL, NULL, 0, 1, 6.0);
```

**`list.ptr_first`** vaut **`NULL`**.

## Contraintes

- Les types, leurs membres et les fonctions portent exactement les noms donnés
  ci-dessus.
- **`calloc`** n'est pas autorisé : toute allocation utilise **`malloc`**.
- **`list`** n'est jamais **`NULL`**, et **`n`** n'est jamais négatif.
- L'appelant libère les nœuds de la liste avec **`free`** quand la liste n'est plus
  utilisée.
