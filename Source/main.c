#include "externe.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 256

// Fonction pour traiter la commande "new" et ses options
void handle_new_command(char *args) {
    int depth = 3;     // Valeur par défaut
    int threads = 1;   // Valeur par défaut

    // On découpe les arguments par espace
    char *token = strtok(args, " ");
    while (token != NULL) {
        if (strncmp(token, "--depth=", 8) == 0) {
            depth = atoi(token + 8); // Récupère le nombre après "--depth="
        } else if (strncmp(token, "--threads=", 10) == 0) {
            threads = atoi(token + 10); // Récupère le nombre après "--threads="
        }
        token = strtok(NULL, " ");
    }

    printf("[Action] Exécution de la commande 'new'\n");
    printf(" -> Profondeur (depth) : %d\n", depth);
    printf(" -> Threads : %d\n", threads);
}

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
            commande_externe(input);
            continue;
        }
        // Commandes externes
    }

    return 0;
}