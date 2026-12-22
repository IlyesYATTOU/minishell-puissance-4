#define _POSIX_C_SOURCE 200809L
#include "externe.h"
#include "analyse.h"
#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

char *find_redirection_symbol(char *commande) {
    char *position = trouver_symbole(commande, "<>");

    if (position == NULL) {
        return NULL;
    }

    static char sortie[] = ">";
    static char entree[] = "<";
    return *position == '>' ? sortie : entree;
}

char *find_redirection_file(char *commande) {
    char *symbol = trouver_symbole(commande, "<>");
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

char *find_redirection_command(char *commande) {
    char *symbol = trouver_symbole(commande, "<>");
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

/** Branche l'entrée ou la sortie standard sur le fichier désigné ; termine le processus en cas d'erreur. */
static void rediriger(char symbole, char *texte) {
    if (trouver_symbole(texte, "<>") != NULL) {
        fprintf(stderr, "Erreur : une seule redirection (< ou >) par commande\n");
        _exit(1);
    }

    char *fichier[MAX_ARGUMENTS];
    int nombre = decouper_arguments(texte, fichier, MAX_ARGUMENTS);
    if (nombre == -1) {
        _exit(1);
    }
    if (nombre == 0) {
        fprintf(stderr, "Erreur : fichier de redirection manquant\n");
        _exit(1);
    }
    if (nombre > 1) {
        fprintf(stderr, "Erreur : un seul fichier attendu après la redirection\n");
        _exit(1);
    }

    int entree = symbole == '<';
    int flags = entree ? O_RDONLY : O_WRONLY | O_CREAT | O_TRUNC;
    int fd = open(fichier[0], flags, 0644);
    if (fd == -1) {
        perror(fichier[0]);
        _exit(1);
    }

    if (dup2(fd, entree ? STDIN_FILENO : STDOUT_FILENO) == -1) {
        perror("dup2");
        _exit(1);
    }
    close(fd);
}

void executer_commande_avec_redirection(char *commande) {
    char *symbole = trouver_symbole(commande, "<>");
    if (symbole != NULL) {
        char type = *symbole;
        *symbole = '\0';
        rediriger(type, symbole + 1);
    }

    char *argv[MAX_ARGUMENTS];
    int argc = decouper_arguments(commande, argv, MAX_ARGUMENTS);
    if (argc == 0) {
        fprintf(stderr, "Erreur : commande manquante\n");
    }
    if (argc <= 0) {
        _exit(1);
    }

    execvp(argv[0], argv);
    perror(argv[0]);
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
    return attendre_processus(pid);
}
