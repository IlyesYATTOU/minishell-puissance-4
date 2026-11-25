#include "structures.h"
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