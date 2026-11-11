#ifndef externe_h
#define externe_h

/** @brief Exécute une commande externe en utilisant la fonction execvp.
 *  @param commande une chaîne de caractères représentant la commande à exécuter.
 *  @return 0 si la commande a été exécutée avec succès, sinon une valeur différente de zéro.
 */
int commande_externe(char *commande);


#endif //externe_h