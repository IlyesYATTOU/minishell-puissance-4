#include "externe.h"
#include "interne/commandes.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 256


int main() {
    char input[MAX_INPUT];

    commandes_init();

    while (1) {
        printf("arena-ai> ");
        fflush(stdout); // S'assure que le texte s'affiche immédiatement

        // Lecture de la commande de l'utilisateur
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Gestion du EOF (Ctrl+D)
        }

        // Suppression du saut de ligne '\n' à la fin de la saisie
        input[strcspn(input, "\n")] = 0;

        // Ignorer les lignes vides
        if (strlen(input) == 0) {
            continue;
        }

        // Commandes internes
        int r = commande_interne(input);
        if (r==-1) {
            break;
        }

        if (r == 1) {
            continue;
        }

        if (find_pipe_position(input) != -1) {
            apply_command_pipe(input);
        } else if (find_redirection_symbol(input) != NULL) {
            apply_command_redirection(input);
        } else {
            commande_externe(input);
        }
        // Commandes externes
    }

    commandes_fin();
    return 0;
}