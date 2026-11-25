#define _POSIX_C_SOURCE 200809L
#include "externe.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>

int commande_externe(char *commande) {
    char *argv[64];
    size_t argc = 0;
    char *read = commande;
    char *write = commande;
    char quote = '\0';
    char *argument = NULL;

    while (*read != '\0') {
        if (quote != '\0') {
            if (*read == quote) {
                quote = '\0';
                read++;
            } else if (*read == '\\' && quote == '"' && read[1] != '\0') {
                read++;
                *write++ = *read++;
            } else {
                *write++ = *read++;
            }
            continue;
        }

        if (*read == '"' || *read == '\'') {
            if (argument == NULL) {
                argument = write;
            }
            quote = *read++;
            continue;
        }

        if (isspace((unsigned char)*read)) {
            if (argument != NULL) {
                *write++ = '\0';
                argv[argc++] = argument;
                argument = NULL;
                if (argc >= sizeof(argv) / sizeof(argv[0]) - 1) {
                    fprintf(stderr, "Erreur : commande trop longue\n");
                    return 1;
                }
            }
            read++;
            continue;
        }

        if (argument == NULL) {
            argument = write;
        }
        *write++ = *read++;
    }

    if (quote != '\0') {
        fprintf(stderr, "Erreur : guillemets non fermes\n");
        return 1;
    }

    if (argument != NULL) {
        *write = '\0';
        argv[argc++] = argument;
    }

    if (argc == 0) {
        return 1;
    }

    if (argc >= sizeof(argv) / sizeof(argv[0])) {
        fprintf(stderr, "Erreur : commande trop longue\n");
        return 1;
    }

    argv[argc] = NULL;

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        execvp(argv[0], argv);
        exit(EXIT_FAILURE);
    }

    if (waitpid(pid, NULL, 0) == -1) {
        return 1;
    }

    return 0;
}

static char *redirection_position(char *commande) {
    if (commande == NULL) {
        return NULL;
    }

    char quote = '\0';
    while (*commande != '\0') {
        if (quote != '\0') {
            if (*commande == quote) {
                quote = '\0';
            }
        } else if (*commande == '"' || *commande == '\'') {
            quote = *commande;
        } else if (*commande == '>' || *commande == '<') {
            return commande;
        }
        commande++;
    }

    return NULL;
}

char* find_redirection_symbol(char *commande) {
    char *position = redirection_position(commande);

    if (position == NULL) {
        return NULL;
    }

    static char sortie[] = ">";
    static char entree[] = "<";
    return *position == '>' ? sortie : entree;
}

char* find_redirection_file(char *commande) {
    char *symbol = redirection_position(commande);
    if (symbol == NULL) {
        return NULL;
    }

    char *file = symbol + 1;
    while (isspace((unsigned char)*file)) {
        file++;
    }

    if (*file == '\0') {
        return NULL;
    }

    if (*file == '"' || *file == '\'') {
        char quote = *file++;
        char *write = file;
        char *read = file;
        while (*read != '\0' && *read != quote) {
            *write++ = *read++;
        }
        if (*read == quote) {
            read++;
        }
        *write = '\0';
        return file;
    }

    char *end = file;
    while (*end != '\0' && !isspace((unsigned char)*end)) {
        end++;
    }
    *end = '\0';

    return file;
}

char* find_redirection_command(char *commande) {
    char *symbol = redirection_position(commande);
    if (symbol == NULL) {
        return NULL;
    }

    char *start = commande;
    for (char *position = commande; position < symbol; position++) {
        if (*position == '|') {
            start = position + 1;
        }
    }

    while (start < symbol && isspace((unsigned char)*start)) {
        start++;
    }

    char *end = symbol;
    while (end > start && isspace((unsigned char)end[-1])) {
        end--;
    }
    *end = '\0';

    return start == end ? NULL : start;
}
