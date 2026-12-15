<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0275 — Student List Delete

**Langage :** C

**Difficulté :** 🔴 difficile

**Compétences testées :**
- listes chaînées
- structures (struct)
- pointeurs sur structures
- allocation dynamique
- typedef / enum / union
- chaînes de caractères

## Tâche

Implémentez une liste chaînée d'étudiants, dans **`ex_0275_StudentListDelete.h`**
et **`ex_0275_StudentListDelete.c`** :

1. Définissez le type **`Student`**, un nœud de la liste : une structure de tag
   **`student`** à trois membres, **`id`** de type **`int`**, **`name`** de type
   tableau de 20 **`char`**, et **`ptr_next`** de type pointeur sur une
   **`struct student`** (le nœud suivant, ou **`NULL`** pour le dernier nœud).
2. Définissez le type **`StudentList`** : une structure de tag **`student_list`** à
   deux membres, **`ptr_first`** et **`ptr_last`**, de type pointeur sur un
   **`Student`** (le premier et le dernier nœud, tous deux **`NULL`** si la liste
   est vide).
3. **`list_create`** retourne une liste vide.
4. **`list_append_back`** alloue un nouveau nœud contenant **`id`** et une copie de
   **`name`**, et l'insère en fin de liste, que la liste soit vide ou non. Elle
   retourne **`true`** en cas de succès. Si l'allocation échoue, la liste reste
   inchangée et la fonction retourne **`false`**.
5. **`list_update`** remplace le nom du premier étudiant dont l'identifiant vaut
   **`id`** par une copie de **`new_name`** et retourne **`true`**. Si aucun
   étudiant n'a cet identifiant, la liste reste inchangée et la fonction retourne
   **`false`**.
6. **`list_delete`** retire de la liste le premier étudiant dont l'identifiant vaut
   **`id`**, libère son nœud et retourne **`true`**. Si aucun étudiant n'a cet
   identifiant, la liste reste inchangée et la fonction retourne **`false`**.
7. **`ex_0275_StudentListDelete`** crée une liste avec **`list_create`**, y ajoute,
   avec **`list_append_back`**, les **`n`** étudiants dont les identifiants sont
   dans **`ids`** et les noms dans **`names`**, du premier au dernier des tableaux,
   puis met à jour l'étudiant **`update_id`** avec **`new_name`** à l'aide de
   **`list_update`**, supprime l'étudiant **`delete_id`** à l'aide de
   **`list_delete`**, et retourne la liste. Si **`list_append_back`** échoue, la
   fonction arrête d'ajouter des étudiants et continue avec la liste construite
   jusque-là.

## Signature

- **`list_create`** ne prend aucun paramètre et retourne une **`StudentList`**.
- **`list_append_back`** prend trois paramètres : **`list`** de type pointeur sur
  une **`StudentList`**, **`id`** de type **`int`**, et **`name`** de type pointeur
  sur des **`char`** constants (le nom du nouvel étudiant). Elle retourne un
  **`bool`**.
- **`list_update`** prend trois paramètres : **`list`** de type pointeur sur une
  **`StudentList`**, **`id`** de type **`int`** (l'identifiant recherché), et
  **`new_name`** de type pointeur sur des **`char`** constants. Elle retourne un
  **`bool`**.
- **`list_delete`** prend deux paramètres : **`list`** de type pointeur sur une
  **`StudentList`**, et **`id`** de type **`int`** (l'identifiant recherché). Elle
  retourne un **`bool`**.
- **`ex_0275_StudentListDelete`** prend six paramètres : **`ids`** de type tableau
  d'**`int`** constants, **`names`** de type tableau de pointeurs sur des
  **`char`** constants, **`n`** de type **`int`** (le nombre d'étudiants),
  **`update_id`** de type **`int`**, **`new_name`** de type pointeur sur des
  **`char`** constants, et **`delete_id`** de type **`int`**. Elle retourne une
  **`StudentList`**.

## Exemples

```c
StudentList list = list_create();
```

**`list.ptr_first`** et **`list.ptr_last`** valent **`NULL`**.

```c
bool ok = list_append_back(&list, 12, "Alice");
```

**`ok`** vaut **`true`** et la liste contient **`(12, "Alice")`** :
**`list.ptr_first`** et **`list.ptr_last`** pointent sur ce nœud, et son
**`ptr_next`** vaut **`NULL`**.

```c
ok = list_append_back(&list, 7, "Bob");
ok = list_append_back(&list, 31, "Chloe");
```

**`ok`** vaut **`true`** et la liste contient, du premier nœud au dernier,
**`(12, "Alice"), (7, "Bob"), (31, "Chloe")`** : **`list.ptr_last`** pointe sur le
nœud **`(31, "Chloe")`**.

```c
ok = list_update(&list, 7, "Bruno");
```

**`ok`** vaut **`true`** et la liste contient
**`(12, "Alice"), (7, "Bruno"), (31, "Chloe")`**.

```c
ok = list_update(&list, 99, "Zoe");
```

**`ok`** vaut **`false`** et la liste est inchangée.

```c
ok = list_delete(&list, 31);
```

**`ok`** vaut **`true`** et la liste contient **`(12, "Alice"), (7, "Bruno")`** :
**`list.ptr_last`** pointe sur le nœud **`(7, "Bruno")`**.

```c
ok = list_delete(&list, 12);
```

**`ok`** vaut **`true`** et la liste contient **`(7, "Bruno")`** :
**`list.ptr_first`** et **`list.ptr_last`** pointent sur ce nœud.

```c
ok = list_delete(&list, 12);
```

**`ok`** vaut **`false`** et la liste est inchangée.

```c
ok = list_delete(&list, 7);
```

**`ok`** vaut **`true`** et la liste est vide : **`list.ptr_first`** et
**`list.ptr_last`** valent **`NULL`**.

```c
int ids[] = {3, 8, 5};
const char *names[] = {"Emma", "Hugo", "Lina"};
StudentList list = ex_0275_StudentListDelete(ids, names, 3, 8, "Hector", 5);
```

La liste contient, du premier nœud au dernier,
**`(3, "Emma"), (8, "Hector")`** : **`list.ptr_last`** pointe sur le nœud
**`(8, "Hector")`**.

```c
int ids[] = {4, 9, 4, 15};
const char *names[] = {"Ana", "Ben", "Cleo", "Dan"};
StudentList list = ex_0275_StudentListDelete(ids, names, 4, 4, "Anna", 4);
```

La liste contient **`(9, "Ben"), (4, "Cleo"), (15, "Dan")`**.

```c
int ids[] = {1, 2};
const char *names[] = {"Max", "Noe"};
StudentList list = ex_0275_StudentListDelete(ids, names, 2, 6, "Paul", 1);
```

La liste contient **`(2, "Noe")`**.

```c
StudentList list = ex_0275_StudentListDelete(NULL, NULL, 0, 1, "Paul", 1);
```

**`list.ptr_first`** et **`list.ptr_last`** valent **`NULL`**.

## Contraintes

- Les types, leurs membres et les fonctions portent exactement les noms donnés
  ci-dessus.
- **`calloc`** n'est pas autorisé : toute allocation utilise **`malloc`**.
- **`list`** n'est jamais **`NULL`**, **`n`** n'est jamais négatif, et chaque nom
  compte moins de 20 caractères.
- L'appelant libère les nœuds de la liste avec **`free`** quand la liste n'est plus
  utilisée.
