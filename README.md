# Puissance 4 — Interpréteur de commandes et IA minimax en C

Interpréteur de commandes en C destiné à piloter un moteur de Puissance 4 doté d'une IA. Projet Système de TELECOM Nancy (2026-2027), en cours de développement.

## État du projet

| Élément | État sur `main` |
|---|---|
| Commandes externes, pipe (`cmd1 \| cmd2`) et redirections (`<`, `>`) | Fait |
| Plateau, historique, détection de victoire et de match nul | Fait |
| IA minimax | Fait, pas encore reliée à l'interpréteur |
| Commandes de jeu (`new`, `config`, `play`, `search`, `moves`, `status`) | Reconnues, sans effet |

## Compilation et lancement

Il faut `make` et un compilateur C avec AddressSanitizer (`gcc` ou `clang`).

```bash
make        # compile
make run    # lance l'interpréteur
make tests  # compile et lance les tests
make clean  # supprime les fichiers générés
```

Exemple :

```text
arena-ai> echo bonjour | wc -c
8
arena-ai> quit
```

## Structure

```text
src/main.c               Boucle de l'interpréteur
src/externe.c            Commandes externes
src/pipe.c               Pipes
src/redirection.c        Redirections
src/interne/structures.c Plateau, historique et minimax
Tests/                   Tests unitaires
Gestion_de_Projet/       Comptes rendus de réunion
```

## Équipe

Louis Bernamont, Daria Katkova, Ilyes Yattou et Wissem Zidane.
