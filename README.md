# Projet Système - Moteur Puissance 4 parallèle

## Membres du projet
- `Bernamont Louis`, groupe 3
- `Katkova Daria`, groupe 3
- `Yattou Ilyes`, groupe 4
- `Zidane Wissem`, groupe 3


## Arborescence du projet

```
.
├── Build
├── Gestion_de_Projet
│   └── Réunions
├── Makefile
├── README.md
├── Tests
└── src
    ├── externe.c
    ├── externe.h
    └── main.c
```

- Build : contient les fichiers .o du projet
- Gestion_de_Projet : contient les documents relatifs à la gestion du projet : les comptes rendus de réunions, les diagrammes de Gantt, etc.
- Source : contient les fichiers sources du projet

## Utililation du projet

Pour compiler le projet:
```bash
make
```

Pour nettoyer le projet (supprimer les fichiers .o et l'exécutable):

```bash
make clean
```

Pour exécuter le projet :

```bash
make run
```

Pour lancer les tests unitaires :

```bash
make tests
```

## Gestion du Git

### Branches principales
- `main` : contient la version stable du projet
- `dev` : contient la version de développement du projet
- `Lot_<lettre_du_lot>/<nom_de_la_feature>` : contient une nouvelle fonctionnalité en cours de développement
- `Gestion_de_Projet` : contient les documents relatifs à la gestion du projet : les comptes rendus de réunions, les diagrammes de Gantt, etc.