#ifndef ANALYSE_H
#define ANALYSE_H

#include <stddef.h>

/** Taille du tableau d'arguments, NULL final compris. */
#define MAX_ARGUMENTS 64

/** @brief Cherche, hors guillemets, le premier caractère appartenant à un ensemble.
 *  @param commande la commande à analyser, éventuellement NULL.
 *  @param symboles les caractères recherchés.
 *  @return un pointeur vers le caractère trouvé, ou NULL.
 *  @note Entre guillemets doubles, un antislash protège le caractère suivant.
 */
char *trouver_symbole(char *commande, const char *symboles);

/** @brief Découpe une commande en arguments, sur place, en retirant les guillemets.
 *  @param commande la commande à découper ; elle est modifiée.
 *  @param argv le tableau rempli avec les arguments, terminé par NULL.
 *  @param taille la taille du tableau argv, NULL final compris.
 *  @return le nombre d'arguments, ou -1 (avec un message sur stderr) en cas d'erreur.
 */
int decouper_arguments(char *commande, char **argv, size_t taille);

#endif // ANALYSE_H
