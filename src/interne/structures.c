#include "structures.h"
#include <stdio.h>
#include <stdlib.h>

Board* create_board(int rows, int cols) {
    if (rows <= 3 || cols <= 3) {
        return NULL; // Vérification des dimensions valides
    }
    Board *board = malloc(sizeof(Board));
    if (board == NULL) {
        return NULL;
    }
    board->rows = rows;
    board->cols = cols;

    // Allocation dynamique du tableau 2D
    board->cases = malloc(rows * sizeof(int*));
    if (board->cases == NULL) {
        free(board);
        return NULL;
    }
    for (int i = 0; i < rows; i++) {
        board->cases[i] = malloc(cols * sizeof(int));
        if (board->cases[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(board->cases[j]);
            }
            free(board->cases);
            free(board);
            return NULL;
        }
        for (int j = 0; j < cols; j++) {
            board->cases[i][j] = 2; // Initialisation des cases à VIDE
        }
    }

    return board;
}

Historique* add_to_history(Historique *history, int joueur, int colonne) {
    Historique *new_entry = malloc(sizeof(Historique));
    if (new_entry == NULL) {
        return history;
    }
    new_entry->joueur = joueur;
    new_entry->colonne = colonne;
    new_entry->suivant = history; // Ajout en tête de liste
    return new_entry;
}

int placer_pion(Board *board, int colonne, int joueur) {
    if (joueur != 0 && joueur != 1) {
        return -1; // Joueur invalide
    }
    if (board == NULL || board->cases == NULL ||
        colonne < 0 || colonne >= board->cols) {
        return -1; // Colonne invalide
    }
    for (int i = board->rows - 1; i >= 0; i--) {
        if (board->cases[i][colonne] == 2) {
            board->cases[i][colonne] = joueur;
            return 0; 
        }
    }
    return -1; // Colonne pleine
}

void destroy_board(Board *board) {
    if (board == NULL) {
        return;
    }
    if (board->cases != NULL) {
        for (int i = 0; i < board->rows; i++) {
            free(board->cases[i]);
        }
    }
    free(board->cases);
    free(board);
}

void destroy_history(Historique *history) {
    while (history != NULL) {
        Historique *suivant = history->suivant;
        free(history);
        history = suivant;
    }
}

void print_board(Board *board) {
    if (board == NULL || board->cases == NULL) {
        return;
    }
    for (int i = 0; i < board->rows; i++) {
        for (int j = 0; j < board->cols; j++) {
            char c;
            switch (board->cases[i][j]) {
                case 0:
                    c = 'X'; // Joueur 1
                    break;
                case 1:
                    c = 'O'; // Joueur 2
                    break;
                default:
                    c = '.'; // Vide
                    break;
            }
            printf("%c ", c);
        }
        printf("\n");
    }
}

int check_victory(Board *board, int joueur) {
    if (board == NULL || board->cases == NULL) {
        return 0;
    }
    // Vérification des lignes
    for (int i = 0; i < board->rows; i++) {
        for (int j = 0; j <= board->cols - 4; j++) {
            if (board->cases[i][j] == joueur &&
                board->cases[i][j + 1] == joueur &&
                board->cases[i][j + 2] == joueur &&
                board->cases[i][j + 3] == joueur) {
                return 1;
            }
        }
    }
    // Vérification des colonnes
    for (int j = 0; j < board->cols; j++) {
        for (int i = 0; i <= board->rows - 4; i++) {
            if (board->cases[i][j] == joueur &&
                board->cases[i + 1][j] == joueur &&
                board->cases[i + 2][j] == joueur &&
                board->cases[i + 3][j] == joueur) {
                return 1;
            }
        }
    }
    // Vérification des diagonales
    for (int i = 0; i <= board->rows - 4; i++) {
        for (int j = 0; j <= board->cols - 4; j++) {
            if (board->cases[i][j] == joueur &&
                board->cases[i + 1][j + 1] == joueur &&
                board->cases[i + 2][j + 2] == joueur &&
                board->cases[i + 3][j + 3] == joueur) {
                return 1;
            }
        }
    }
    for (int i = 3; i < board->rows; i++) {
        for (int j = 0; j <= board->cols - 4; j++) {
            if (board->cases[i][j] == joueur &&
                board->cases[i - 1][j + 1] == joueur &&
                board->cases[i - 2][j + 2] == joueur &&
                board->cases[i - 3][j + 3] == joueur) {
                return 1;
            }
        }
    }
    return 0;
}

void print_history(Historique *history) {
    if (history == NULL) {
        return;
    }
    print_history(history->suivant);
    printf("Joueur %d a joué dans la colonne %d\n", history->joueur, history->colonne);
}

int check_draw(Board *board) {
    if (board == NULL || board->cases == NULL) {
        return 0;
    }
    for (int j = 0; j < board->cols; j++) {
        if (board->cases[0][j] == 2) {
            return 0; // Il y a encore des cases vides
        }
    }
    return 1; // Le plateau est plein
}