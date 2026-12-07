#include "externe.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 256


int main() {
    char input[MAX_INPUT];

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
        
        if (strcmp(input, "quit") == 0) {
            break; //Quitte le programme, seule commande interne pour l'instant
        } else if (strncmp(input, "new", 3) == 0) {
            continue;
        } else if (strcmp(input, "config") == 0) {
            continue;
        } else if (strcmp(input, "play") == 0) {
            continue;
        } else if (strcmp(input, "search") == 0) {
            continue;
        } else if (strcmp(input, "moves") == 0) {
            continue;
        } else if (strcmp(input, "status") == 0) {
            continue;
        } else {
            if (find_pipe_position(input) != -1) {
                apply_command_pipe(input);
            } else if (find_redirection_symbol(input) != NULL) {
                apply_command_redirection(input);
            } else {
                commande_externe(input);
            }
            continue;
        }
        // Commandes externes
    }

    return 0;
}