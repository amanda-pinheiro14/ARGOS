<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0265 — Temperature List Create

**Langage :** C

**Difficulté :** 🟡 moyen

**Compétences testées :**
- listes chaînées
- structures (struct)
- pointeurs sur structures
- allocation dynamique
- typedef / enum / union

## Tâche

Implémentez une liste chaînée de températures, dans
**`ex_0265_TemperatureListCreate.h`** et **`ex_0265_TemperatureListCreate.c`** :

1. Définissez le type **`Temperature`**, un nœud de la liste : une structure de
   tag **`temperature`** à deux membres, **`celsius`** de type **`double`** et
   **`ptr_next`** de type pointeur sur une **`struct temperature`** (le nœud
   suivant, ou **`NULL`** pour le dernier nœud).
2. Définissez le type **`TemperatureList`** : une structure de tag
   **`temperature_list`** à un membre, **`ptr_first`** de type pointeur sur un
   **`Temperature`** (le premier nœud, ou **`NULL`** si la liste est vide).
3. **`list_create`** retourne une liste vide.
4. **`list_append_front`** alloue un nouveau nœud contenant **`celsius`** et
   l'insère en tête de la liste, que la liste soit vide ou non. Elle retourne
   **`true`** en cas de succès. Si l'allocation échoue, la liste reste inchangée et
   la fonction retourne **`false`**.
5. **`ex_0265_TemperatureListCreate`** crée une liste avec **`list_create`**, y
   ajoute les **`n`** valeurs du tableau **`values`**, de la première à la
   dernière, avec **`list_append_front`**, et retourne la liste. Si
   **`list_append_front`** échoue, la fonction arrête d'ajouter des valeurs et
   retourne la liste construite jusque-là.

## Signature

- **`list_create`** ne prend aucun paramètre et retourne une
  **`TemperatureList`**.
- **`list_append_front`** prend deux paramètres : **`list`** de type pointeur sur
  une **`TemperatureList`**, et **`celsius`** de type **`double`** (la valeur du
  nouveau nœud). Elle retourne un **`bool`**.
- **`ex_0265_TemperatureListCreate`** prend deux paramètres : **`values`** de type
  tableau de **`double`** constants, et **`n`** de type **`int`** (le nombre de
  valeurs). Elle retourne une **`TemperatureList`**.

## Exemples

```c
TemperatureList list = list_create();
```

**`list.ptr_first`** vaut **`NULL`**.

```c
bool ok = list_append_front(&list, 21.5);
```

**`ok`** vaut **`true`** et la liste contient **`21.5`** :
**`list.ptr_first->celsius`** vaut **`21.5`** et **`list.ptr_first->ptr_next`**
vaut **`NULL`**.

```c
ok = list_append_front(&list, -3.0);
```

**`ok`** vaut **`true`** et la liste contient, du premier nœud au dernier,
**`-3.0, 21.5`**.

```c
double values[] = {12.5, -4.0, 30.25};
TemperatureList list = ex_0265_TemperatureListCreate(values, 3);
```

La liste contient, du premier nœud au dernier, **`30.25, -4.0, 12.5`** : les
valeurs sont dans l'ordre inverse du tableau.

```c
double values[] = {7.0};
TemperatureList list = ex_0265_TemperatureListCreate(values, 1);
```

La liste contient **`7.0`**.

```c
TemperatureList list = ex_0265_TemperatureListCreate(NULL, 0);
```

**`list.ptr_first`** vaut **`NULL`**.

## Contraintes

- Les types, leurs membres et les fonctions portent exactement les noms donnés
  ci-dessus.
- **`calloc`** n'est pas autorisé : toute allocation utilise **`malloc`**.
- **`list`** n'est jamais **`NULL`**, et **`n`** n'est jamais négatif.
- L'appelant libère les nœuds de la liste avec **`free`** quand la liste n'est plus
  utilisée.
