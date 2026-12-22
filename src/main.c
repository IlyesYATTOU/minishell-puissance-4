#include "externe.h"

#include <stdio.h>
#include <string.h>

#define MAX_INPUT 256


int main(void) {
    char input[MAX_INPUT];

    while (1) {
        printf("arena-ai> ");
        fflush(stdout); // S'assure que le texte s'affiche immédiatement

        // Lecture de la commande de l'utilisateur
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\n");
            break; // Gestion du EOF (Ctrl+D)
        }

        // Ligne plus longue que le tampon : le reste est ignoré, pas exécuté
        if (strchr(input, '\n') == NULL) {
            int trop_longue = 0;
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
                trop_longue = 1;
            }
            if (trop_longue) {
                fprintf(stderr, "Erreur : ligne trop longue (%d caractères au maximum)\n", MAX_INPUT - 1);
                continue;
            }
        }

        // Suppression du saut de ligne '\n' à la fin de la saisie
        input[strcspn(input, "\n")] = 0;

        // Ignorer les lignes vides
        if (strlen(input) == 0) {
            continue;
        }

        // Commandes internes : seul le premier mot compte
        char nom[MAX_INPUT];
        if (sscanf(input, "%s", nom) != 1) {
            continue; // Ligne composée uniquement d'espaces
        }

        if (strcmp(nom, "quit") == 0) {
            break;
        } else if (strcmp(nom, "new") == 0 || strcmp(nom, "config") == 0 ||
                   strcmp(nom, "play") == 0 || strcmp(nom, "search") == 0 ||
                   strcmp(nom, "moves") == 0 || strcmp(nom, "status") == 0) {
            continue; // Commandes de jeu : reconnues, pas encore reliées au moteur
        }

        // Commandes externes
        if (find_pipe_position(input) != -1) {
            apply_command_pipe(input);
        } else if (find_redirection_symbol(input) != NULL) {
            apply_command_redirection(input);
        } else {
            commande_externe(input);
        }
    }

    return 0;
}
