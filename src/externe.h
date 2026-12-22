#ifndef EXTERNE_H
#define EXTERNE_H

#include <sys/types.h>

/** @brief Exécute une commande externe en utilisant la fonction execvp.
 *  @param commande une chaîne de caractères représentant la commande à exécuter.
 *  @return le statut de la commande (127 si elle est introuvable), ou 1 en cas d'erreur du minishell.
 *  @note Cette fonction utilise fork pour créer un processus enfant et execvp pour exécuter la commande.
 *  @author Louis Bernamont
 */
int commande_externe(char *commande);

/** @brief Attend la fin d'un processus enfant.
 *  @param pid l'identifiant du processus à attendre.
 *  @return son code de sortie, 128 + numéro du signal s'il a été tué, ou 1 si l'attente échoue.
 */
int attendre_processus(pid_t pid);

/** @brief Recherche le premier symbole de redirection dans une commande.
 *  @param commande une chaîne de caractères représentant la commande à analyser.
 *  @return un pointeur vers le premier symbole de redirection trouvé, ou NULL si aucun symbole n'a été trouvé.
 *  @author Louis Bernamont
 */
char *find_redirection_symbol(char *commande);

/** @brief Recherche le fichier de redirection associé à une commande.
 *  @param commande une chaîne de caractères représentant la commande à analyser.
 *  @return un pointeur vers le nom du fichier de redirection trouvé, ou NULL si aucun fichier n'a été trouvé.
 *  @author Louis Bernamont
 */
char *find_redirection_file(char *commande);

/** @brief Recherche la commande associée à une redirection dans une commande.
 *  @param commande une chaîne de caractères représentant la commande à analyser.
 *  @return un pointeur vers la commande trouvée, ou NULL si aucune commande n'a été trouvée.
 *  @author Louis Bernamont
 */
char *find_redirection_command(char *commande);

/** @brief Recherche la position du premier symbole de pipe dans une commande.
 *  @param commande une chaîne de caractères représentant la commande à analyser.
 *  @return l'index du premier symbole de pipe trouvé, ou -1 si aucun symbole n'a été trouvé.
 *  @author Ilyes Yattou
 */
int find_pipe_position(char *commande);

/** @brief Récupère la première commande avant le symbole de pipe dans une commande.
 *  @param commande une chaîne de caractères représentant la commande à analyser.
 *  @return une copie de la première commande, à libérer avec free, ou NULL en cas d'échec.
 *  @author Ilyes Yattou
 */
char *get_pipe_command1(char *commande);

/** @brief Récupère la deuxième commande après le symbole de pipe dans une commande.
 *  @param commande une chaîne de caractères représentant la commande à analyser.
 *  @return une copie de la deuxième commande, à libérer avec free, ou NULL en cas d'échec.
 *  @author Ilyes Yattou
 */
char *get_pipe_command2(char *commande);

/** @brief Applique une commande avec un pipe.
 *  @param commande une chaîne de caractères représentant la commande à exécuter.
 *  @return le statut de la seconde commande, ou 1 en cas d'erreur du minishell.
 *  @author Ilyes Yattou
 */
int apply_command_pipe(char *commande);

/** @brief Applique une redirection standard à une commande externe.
 *  @param commande la commande contenant une redirection < ou >.
 *  @return le statut de la commande exécutée.
 *  @author Ilyes Yattou
 */
int apply_command_redirection(char *commande);

/** @brief Exécute une commande après application d'une redirection éventuelle.
 *  @param commande la commande à exécuter.
 *  @attention À appeler dans un processus enfant : cette fonction ne rend jamais la main.
 *  @author Ilyes Yattou
 */
void executer_commande_avec_redirection(char *commande);

#endif // EXTERNE_H
