#include "analyse.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

char *trouver_symbole(char *commande, const char *symboles) {
    if (commande == NULL) {
        return NULL;
    }

    char quote = '\0';
    for (char *position = commande; *position != '\0'; position++) {
        if (quote != '\0') {
            if (*position == quote) {
                quote = '\0';
            } else if (*position == '\\' && quote == '"' && position[1] != '\0') {
                position++;
            }
        } else if (*position == '"' || *position == '\'') {
            quote = *position;
        } else if (strchr(symboles, *position) != NULL) {
            return position;
        }
    }

    return NULL;
}

int decouper_arguments(char *commande, char **argv, size_t taille) {
    size_t argc = 0;
    char *read = commande;
    char *write = commande;
    char *argument = NULL;
    char quote = '\0';

    while (*read != '\0') {
        if (quote != '\0') {
            if (*read == quote) {
                quote = '\0';
                read++;
                continue;
            }
            if (*read == '\\' && quote == '"' && read[1] != '\0') {
                read++;
            }
            *write++ = *read++;
            continue;
        }

        if (isspace((unsigned char)*read)) {
            read++;
            if (argument != NULL) {
                *write++ = '\0';
                argument = NULL;
            }
            continue;
        }

        // Début d'un nouvel argument
        if (argument == NULL) {
            if (argc + 1 >= taille) {
                fprintf(stderr, "Erreur : trop d'arguments\n");
                return -1;
            }
            argument = write;
            argv[argc++] = argument;
        }

        if (*read == '"' || *read == '\'') {
            quote = *read++;
        } else {
            *write++ = *read++;
        }
    }

    if (quote != '\0') {
        fprintf(stderr, "Erreur : guillemets non fermés\n");
        return -1;
    }

    // Sans argument en cours, write peut désigner un '\0' déjà posé
    if (argument != NULL) {
        *write = '\0';
    }
    argv[argc] = NULL;
    return (int)argc;
}
