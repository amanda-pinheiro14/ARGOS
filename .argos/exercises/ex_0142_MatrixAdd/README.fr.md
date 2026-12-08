<!-- Generated at publication from metadata.json — do not edit by hand -->

# 0142 — Matrix Add

**Langage :** C

**Difficulté :** 🟢 facile

**Compétences testées :**
- tableaux 2D / matrices
- tableaux 2D en paramètre

## Tâche

Implémentez **`ex_0142_MatrixAdd`** pour qu'elle additionne deux matrices
d'entiers et stocke le résultat dans une troisième matrice. Les trois matrices
ont **`NB_COLS`** colonnes, une constante définie dans
**`ex_0142_MatrixAdd.h`** ; leur nombre de lignes est passé en paramètre.

## Signature

**`ex_0142_MatrixAdd`** prend les deux matrices à additionner, puis la matrice
résultat (toutes trois des tableaux 2D d'**`int`** à **`NB_COLS`** colonnes),
puis leur nombre de lignes **`nbRows`** (**`int`**), dans cet ordre, et ne
retourne rien (**`void`**).

## Exemples

Avec **`NB_COLS`** égal à **`3`** et les matrices suivantes :

```c
int a[][NB_COLS] = {{1, 2, 3}, {4, 5, 6}};
int b[][NB_COLS] = {{10, -2, 0}, {-4, 7, 1}};
int result[2][NB_COLS];
```

après **`ex_0142_MatrixAdd(a, b, result, 2)`**, **`result`** contient
**`{{11, 0, 3}, {0, 12, 7}}`**, et **`a`** et **`b`** sont inchangées.

## Contraintes

- **`nbRows`** vaut au moins 1 et les trois matrices ont **`nbRows`** lignes.
- Chaque somme tient dans un **`int`**.
