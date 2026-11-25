#include "../src/interne/structures.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>


int main(void) {
    assert(create_board(3, 4) == NULL);
    assert(create_board(4, 3) == NULL);
    assert(create_board(0, 5) == NULL);
    assert(create_board(5, -1) == NULL);

    Board *board = create_board(4, 5);
    assert(board != NULL);
    assert(board->rows == 4);
    assert(board->cols == 5);
    assert(board->cases != NULL);

    for (int i = 0; i < board->rows; i++) {
        for (int j = 0; j < board->cols; j++) {
            assert(board->cases[i][j] == 2);
        }
    }

    assert(placer_pion(NULL, 0, 0) == -1);
    assert(placer_pion(board, -1, 0) == -1);
    assert(placer_pion(board, board->cols, 0) == -1);

    assert(placer_pion(board, 1, 0) == 0);
    assert(board->cases[3][1] == 0);
    assert(placer_pion(board, 1, 1) == 0);
    assert(board->cases[2][1] == 1);
    assert(placer_pion(board, 1, 0) == 0);
    assert(board->cases[1][1] == 0);
    assert(placer_pion(board, 1, 1) == 0);
    assert(board->cases[0][1] == 1);
    assert(placer_pion(board, 1, 0) == -1);

    Historique *history = NULL;
    history = add_to_history(history, 0, 2);
    assert(history != NULL);
    assert(history->joueur == 0);
    assert(history->colonne == 2);
    assert(history->suivant == NULL);

    history = add_to_history(history, 1, 4);
    assert(history != NULL);
    assert(history->joueur == 1);
    assert(history->colonne == 4);
    assert(history->suivant != NULL);
    assert(history->suivant->joueur == 0);
    assert(history->suivant->colonne == 2);

    destroy_history(history);
    destroy_board(board);

    printf("\033[32mtest_structures passed!\033[0m\n");
    return 0;
}