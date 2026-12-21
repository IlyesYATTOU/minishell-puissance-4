#ifndef STRUCTURES_H
#define STRUCTURES_H
#include <stdatomic.h>

extern atomic_llong minmax_noeuds;
extern atomic_bool *minmax_stop;

/** 
 * @brief Représente le plateau de jeu dans le jeu de puissance 4.
 * @param cases un tableau 2D représentant les cases du plateau ( 0 ou 1 si occupée par le joueur correspondant, 2 sinon).
 * @param rows le nombre de lignes du plateau.
 * @param cols le nombre de colonnes du plateau.
 * @addtogroup structures
 * @author Louis Bernamont
 */
typedef struct Board {
    int **cases; 
    int rows; 
    int cols; 
} Board;


/** @brief Représente l'historique des coups joués dans le jeu de puissance 4 dans une liste chainée.
 *  @param joueur le joueur qui a joué le coup (0 ou 1).
 *  @param colonne la colonne dans laquelle le coup a été joué.
 *  @param suivant un pointeur vers le prochain élément de l'historique.
 *  @addtogroup structures 
 *  @attention L'historique doit être mis à jour à chaque coup joué par le joueur ou par l'IA.
 *  @author Louis Bernamont
 */
typedef struct Historique_ {
    int joueur;
    int colonne;
    struct Historique_ *suivant;
} Historique;

/** @brief Crée un plateau de jeu avec les dimensions spécifiées.
 *  @param rows le nombre de lignes du plateau.
 *  @param cols le nombre de colonnes du plateau.
 *  @return un pointeur vers le plateau de jeu créé, ou NULL si les dimensions sont invalides.
 *  @author Louis Bernamont
 */
Board* create_board(int rows, int cols);

/** @brief Ajoute un coup à l'historique des coups joués.
 *  @param history un pointeur vers l'historique actuel.
 *  @param joueur le joueur qui a joué le coup.
 *  @param colonne la colonne dans laquelle le coup a été joué.
 *  @return un pointeur vers le nouvel historique mis à jour.
 *  @author Louis Bernamont
 */
Historique* add_to_history(Historique *history, int joueur, int colonne);

/** @brief Place un pion dans la colonne spécifiée du plateau de jeu.
 *  @param board un pointeur vers le plateau de jeu.
 *  @param colonne la colonne dans laquelle placer le pion.
 *  @param joueur le joueur qui place le pion.
 *  @return 0 si le pion a été placé avec succès, -1 si la colonne est invalide ou pleine.
 *  @author Louis Bernamont
 */
int placer_pion(Board *board, int colonne, int joueur);

/** @brief Libère la mémoire allouée pour le plateau de jeu.
 *  @param board un pointeur vers le plateau de jeu à détruire.
 *  @author Louis Bernamont
 */
void destroy_board(Board *board);

/**
 * @brief Libère la mémoire allouée pour l'historique des coups joués.
 * @param history un pointeur vers l'historique à détruire.
 * @author Louis Bernamont
 */
void destroy_history(Historique *history);

/**
 * @brief Affiche le plateau de jeu dans la console.
 * @param board un pointeur vers le plateau de jeu à afficher.
 * @author Louis Bernamont
 */
void print_board(Board *board);

/**
 * @brief Vérifie si un joueur a gagné la partie.
 * @param board un pointeur vers le plateau de jeu.
 * @param joueur le joueur à vérifier (0 ou 1).
 * @return 1 si le joueur a gagné, 0 sinon.
 * @author Louis Bernamont
 */
int check_victory(Board *board, int joueur);

/**
 * @brief Affiche l'historique des coups joués dans la console, des plus ancien aux plus récents.
 * @param history un pointeur vers l'historique à afficher.
 * @author Louis Bernamont
 */
void print_history(Historique *history);

/**
 * @brief Vérifie si le plateau de jeu est plein, ce qui indique un match nul.
 * @param board un pointeur vers le plateau de jeu.
 * @return 1 si le plateau est plein (match nul), 0 sinon.
 * @author Louis Bernamont
 */
int check_draw(Board *board);

/**
 * @brief Counts the tiles owned by a player.
 * @param board the board to evaluate.
 * @param player the player whose tiles are counted (0 or 1).
 * @return the number of tiles owned by the player, or 0 for invalid input.
 */
int heuristic(Board *board, int player);

/**
 * @brief Evaluates the best minimax score for the player to move.
 * @param board the board to evaluate; it is not modified.
 * @param player the player to move (0 or 1).
 * @param max_depth the maximum search depth in plies.
 * @return the tile-count advantage for player, or a terminal win/loss score.
 */
int minmax(Board *board, int player, int max_depth);

#endif // STRUCTURES_H
