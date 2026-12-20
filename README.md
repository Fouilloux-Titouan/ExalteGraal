# Exalté Graal

Jeu en C où deux joueurs envoient leurs chevaliers (équipés d'armes, potions et montures) accomplir des quêtes.
## Arborescence

- `src/` : code source et en-têtes
- `test/` : tests unitaires
- `machine/` : codes des séances machines
- `rapport/` : rapport du projet
- `Makefile` : compilation, exécution et tests

## Compilation

```bash
make
```

Options de compilation (défaut : `GAUSSIAN` et `LINEAR`) :

```bash
make RANDOM_FUN=UNIFORM TRANSFORM_FUN=TANH
```

## Exécution

```bash
./project [-s seed] [-q quest_opt] [-n nb_turns] [-v]
```

- `-s` : graine aléatoire (défaut : `time(NULL)`)
- `-q` : option d'initialisation des quêtes (défaut : `0`)
- `-n` : nombre de tours (défaut : `10`)
- `-v` : mode verbeux

## Autres commandes

```bash
make compile_code && ./project # compile et lance ./project
make debug   # compile et lance ./project -v
make test    # compile et lance les tests
make helper  # compile et lance machine/helper.c
make clean   # supprime les binaires et fichiers temporaires
```
