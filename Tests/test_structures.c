#include "../src/interne/structures.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>


static void clear_board(Board *board) {
    for (int i = 0; i < board->rows; i++) {
        for (int j = 0; j < board->cols; j++) {
            board->cases[i][j] = 2;
        }
    }
}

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

    print_board(board);

    Board *victory_board = create_board(6, 7);
    assert(victory_board != NULL);
    assert(check_victory(NULL, 0) == 0);
    assert(check_victory(victory_board, 0) == 0);
    assert(check_draw(NULL) == 0);
    assert(check_draw(victory_board) == 0);

    for (int j = 3; j < 6; j++) {
        victory_board->cases[5][j] = 0;
    }
    assert(check_victory(victory_board, 0) == 0);
    assert(check_victory(victory_board, 1) == 0);
    victory_board->cases[5][6] = 0;
    assert(check_victory(victory_board, 0) == 1);
    assert(check_victory(victory_board, 1) == 0);

    Board *search_board = create_board(4, 4);
    assert(search_board != NULL);
    search_board->cases[3][0] = 0;
    search_board->cases[3][1] = 0;
    search_board->cases[3][2] = 0;
    search_board->cases[2][1] = 1;
    assert(heuristic(search_board, 0) == 3);
    assert(heuristic(search_board, 1) == 1);
    assert(minmax(search_board, 0, 1) > 10000);
    assert(search_board->cases[3][3] == 2);
    assert(minmax(search_board, 0, 0) == 2);
    destroy_board(search_board);

    Board *blocking_board = create_board(4, 4);
    assert(blocking_board != NULL);
    blocking_board->cases[3][0] = 1;
    blocking_board->cases[3][1] = 1;
    blocking_board->cases[3][2] = 1;
    assert(minmax(blocking_board, 0, 2) > -10000);
    assert(blocking_board->cases[3][3] == 2);
    destroy_board(blocking_board);

    clear_board(victory_board);
    for (int i = 2; i < 6; i++) {
        victory_board->cases[i][6] = 1;
    }
    assert(check_victory(victory_board, 1) == 1);
    assert(check_victory(victory_board, 0) == 0);

    clear_board(victory_board);
    for (int i = 0; i < 4; i++) {
        victory_board->cases[i][i] = 0;
    }
    assert(check_victory(victory_board, 0) == 1);
    assert(check_victory(victory_board, 1) == 0);

    clear_board(victory_board);
    for (int i = 0; i < 4; i++) {
        victory_board->cases[5 - i][i] = 1;
    }
    assert(check_victory(victory_board, 1) == 1);
    assert(check_victory(victory_board, 0) == 0);

    clear_board(victory_board);
    for (int i = 0; i < victory_board->rows; i++) {
        for (int j = 0; j < victory_board->cols; j++) {
            victory_board->cases[i][j] = (i + j) % 2;
        }
    }
    victory_board->cases[0][3] = 2;
    assert(check_draw(victory_board) == 0);
    victory_board->cases[0][3] = 0;
    assert(check_draw(victory_board) == 1);
    destroy_board(victory_board);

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
    print_history(history);
    destroy_history(history);
    destroy_board(board);

    printf("\033[32mtest_structures passed!\033[0m\n");
    return 0;
}