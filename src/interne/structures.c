#include "structures.h"
#include <stdio.h>
#include <stdlib.h>

#define MINMAX_WIN_SCORE 1000000

atomic_llong minmax_noeuds;
atomic_bool *minmax_stop;

static int minmax_search(Board *board, int player, int root_player, int depth) {
    int opponent = 1 - root_player;
    
    atomic_fetch_add(&minmax_noeuds, 1);
    if (minmax_stop && atomic_load(minmax_stop)) {
        return 0;
    }

    if (check_victory(board, root_player)) {
        return MINMAX_WIN_SCORE;
    }
    if (check_victory(board, opponent)) {
        return -MINMAX_WIN_SCORE;
    }
    if (depth == 0 || check_draw(board)) {
        return heuristic(board, root_player) - heuristic(board, opponent);
    }

    int maximizing = player == root_player;
    int best_score = maximizing ? -MINMAX_WIN_SCORE : MINMAX_WIN_SCORE;
    int found_move = 0;

    for (int col = 0; col < board->cols; col++) {
        int row = board->rows - 1;
        while (row >= 0 && board->cases[row][col] != 2) {
            row--;
        }
        if (row < 0) {
            continue;
        }

        board->cases[row][col] = player;
        int score = minmax_search(board, 1 - player, root_player, depth - 1);
        board->cases[row][col] = 2;
        found_move = 1;

        if ((maximizing && score > best_score) ||
            (!maximizing && score < best_score)) {
            best_score = score;
        }
    }

    if (!found_move) {
        return heuristic(board, root_player) - heuristic(board, opponent);
    }
    return best_score;
}

int heuristic(Board *board, int player) {
    if (board == NULL || board->cases == NULL ||
        (player != 0 && player != 1)) {
        return 0;
    }

    int count = 0;
    for (int row = 0; row < board->rows; row++) {
        if (board->cases[row] == NULL) {
            return 0;
        }
        for (int col = 0; col < board->cols; col++) {
            if (board->cases[row][col] == player) {
                count++;
            }
        }
    }
    return count;
}

int minmax(Board *board, int player, int max_depth) {
    if (board == NULL || board->cases == NULL || board->rows <= 0 ||
        board->cols <= 0 || (player != 0 && player != 1) || max_depth < 0) {
        return 0;
    }
    for (int row = 0; row < board->rows; row++) {
        if (board->cases[row] == NULL) {
            return 0;
        }
    }
    return minmax_search(board, player, player, max_depth);
}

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