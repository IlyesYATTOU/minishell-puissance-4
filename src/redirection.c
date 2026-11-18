#define _POSIX_C_SOURCE 200809L
#include "externe.h"
#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static char *retirer_espace(char *texte) {
    while (isspace((unsigned char)*texte)) {
        texte++;
    }

    char *fin = texte + strlen(texte);
    while (fin > texte && isspace((unsigned char)fin[-1])) {
        fin--;
    }
    *fin = '\0';

    return texte;
}

void executer_commande_avec_redirection(char *commande) {
    char *output = strchr(commande, '>');
    char *input = strchr(commande, '<');
    char *symbol = output;

    if (symbol == NULL || (input != NULL && input < symbol)) {
        symbol = input;
    }

    if (symbol != NULL) {
        char symbol_char = *symbol;
        *symbol = '\0';
        char *fichier = retirer_espace(symbol + 1);

        if (*fichier == '\0') {
            fprintf(stderr, "Erreur : fichier de redirection manquant\n");
            _exit(1);
        }

        int flags;
        int cible;
        if (symbol_char == '<') {
            flags = O_RDONLY;
            cible = STDIN_FILENO;
        } else {
            flags = O_WRONLY | O_CREAT | O_TRUNC;
            cible = STDOUT_FILENO;
        }

        int fd = open(fichier, flags, 0644);
        if (fd == -1) {
            perror("open");
            _exit(1);
        }

        if (dup2(fd, cible) == -1) {
            perror("dup2");
            close(fd);
            _exit(1);
        }
        close(fd);
    }

    char *argv[64];
    size_t argc = 0;
    char *token = strtok(retirer_espace(commande), " \t\n");

    while (token != NULL && argc < 63) {
        argv[argc++] = token;
        token = strtok(NULL, " \t\n");
    }

    if (token != NULL || argc == 0) {
        fprintf(stderr, "Erreur : commande invalide ou trop longue\n");
        _exit(1);
    }

    argv[argc] = NULL;
    execvp(argv[0], argv);
    perror("execvp");
    _exit(127);
}

int apply_command_redirection(char *commande) {
    char *copy = strdup(commande);
    if (copy == NULL) {
        perror("strdup");
        return 1;
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        free(copy);
        return 1;
    }

    if (pid == 0) {
        executer_commande_avec_redirection(copy);
    }

    free(copy);
    int status;
    if (waitpid(pid, &status, 0) == -1) {
        return 1;
    }

    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}
