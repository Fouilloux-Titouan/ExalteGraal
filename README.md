# Exalté Graal

Simulation algorithmique en C d'un jeu de gestion de chevaliers et d'affectation de quêtes (inspiré de *Sovereign Tower*), réalisée dans le cadre du projet d'algorithmique et programmation.

## Présentation

Plusieurs joueurs (2 par défaut) recrutent des chevaliers dotés de 6 caractéristiques (`STR`, `AGI`, `CHA`, `MAG`, `WIT`, `LUC`) et les affectent à des quêtes affichées sur un panneau commun. À chaque tour :
1. Les quêtes en cours progressent (les chevaliers qui terminent gagnent +1 dans une caractéristique aléatoire et rapportent des points à leur joueur).
2. Les joueurs recrutent un chevalier s'ils n'ont pas atteint la limite (`PLAYER_MAX_ENTITIES`).
3. Le panneau de quêtes est renouvelé selon la difficulté du tour.
4. Les joueurs proposent des affectations ; les meilleurs scores strictement positifs remportent chaque quête.

## Structure du projet

```text
.
├── Makefile
├── src/        # Code source (stat.c, quest.c, boucle de jeu, etc.)
└── test/       # Tests unitaires et fonctionnels
