# Minishell Puissance 4

Interpréteur de commandes en C destiné à piloter un moteur de Puissance 4 doté d'une IA. Projet Système de TELECOM Nancy (2026-2027), en cours de développement.

**Technologies** : C99, appels système POSIX, Make

## Aperçu

![Session de l'interpréteur : commandes, pipe, redirections et commande inconnue](captures/session.png)

![Les quatre programmes de test réussis](captures/tests.png)

## État du projet

| Élément | État sur `main` |
|---|---|
| Commandes externes, pipe (`cmd1 \| cmd2`) et redirections (`<`, `>`) | Fait |
| Plateau, historique, détection de victoire et de match nul | Fait |
| IA minimax | Fait, pas encore reliée à l'interpréteur |
| Commandes de jeu (`new`, `config`, `play`, `search`, `moves`, `status`) | Reconnues, sans effet ; développement en cours sur la branche `commandes_internes` |

## Compilation et lancement

Il faut `make` et un compilateur C avec AddressSanitizer (`gcc` ou `clang`). Il n'y a pas d'autre dépendance.

```bash
make        # compile l'exécutable ./main
make run    # compile si besoin et lance l'interpréteur
make tests  # compile et lance tous les tests
make clean  # supprime les fichiers générés
```

Pour choisir le compilateur : `make CC=clang`.

## Utilisation

```text
arena-ai> echo bonjour | wc -c
8
arena-ai> echo "a | b" > notes.txt
arena-ai> cat < notes.txt
a | b
arena-ai> nexistepas
nexistepas: No such file or directory
arena-ai> quit
```

`quit` ou Ctrl+D ferme l'interpréteur. Les guillemets simples et doubles protègent les espaces et les symboles `|`, `<` et `>`.

## Tests

`make tests` lance les quatre programmes de `Tests/` et renvoie une erreur si l'un d'eux échoue :

| Programme | Ce qui est vérifié |
|---|---|
| `test_externe` | Découpage en arguments, guillemets, recherche des symboles, statut des commandes |
| `test_pipe_redirection` | Exécution des pipes et des redirections, syntaxes refusées |
| `test_structures` | Plateau, victoire, match nul, historique et minimax |
| `test_interpreteur` | L'exécutable `./main` : `quit`, commande inexistante, ligne trop longue |

La CI GitLab (`.gitlab-ci.yml`) lance la même commande.

## Structure

```text
src/main.c                Boucle de l'interpréteur
src/analyse.c             Découpage en arguments, guillemets, recherche de symboles
src/externe.c             Lancement et attente des commandes externes
src/pipe.c                Pipes
src/redirection.c         Redirections
src/interne/structures.c  Plateau, historique et minimax
Tests/                    Tests
Gestion_de_Projet/        Comptes rendus de réunion
Build/                    Fichiers compilés (ignorés par git)
captures/                 Images de ce README
```

Le Makefile compile automatiquement tout fichier `.c` ajouté dans `src/` ou `src/interne/`.

## Limites

- On ne peut pas encore jouer depuis l'interpréteur : le plateau et minimax ne sont utilisés que par les tests.
- Un seul pipe par ligne, une seule redirection par commande ; `>>` n'est pas pris en charge.
- 255 caractères par ligne et 63 arguments par commande au maximum.
- Pas de `cd`, de variables, de jokers (`*`) ni d'exécution en arrière-plan.
- Ctrl+C ferme aussi l'interpréteur.

## Équipe

Louis Bernamont, Daria Katkova, Ilyes Yattou et Wissem Zidane.
