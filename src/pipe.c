#define _POSIX_C_SOURCE 200809L
#include "externe.h"
#include "analyse.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

int find_pipe_position(char *commande) {
    char *position = trouver_symbole(commande, "|");
    return position == NULL ? -1 : (int)(position - commande);
}

char *get_pipe_command1(char *commande) {
    int pipe_position = find_pipe_position(commande);
    if (pipe_position == -1) {
        return NULL;
    }

    char *command1 = strndup(commande, pipe_position);
    if (command1 == NULL) {
        perror("strndup");
    }
    return command1;
}

char *get_pipe_command2(char *commande) {
    int pipe_position = find_pipe_position(commande);
    if (pipe_position == -1) {
        return NULL;
    }

    char *command2 = strdup(commande + pipe_position + 1);
    if (command2 == NULL) {
        perror("strdup");
    }
    return command2;
}

/** Lance une commande dont le descripteur standard `cible` est relié à une extrémité du pipe. */
static pid_t lancer_cote_pipe(char *commande, int pipefd[2], int extremite, int cible) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
    }

    if (pid == 0) {
        if (dup2(extremite, cible) == -1) {
            perror("dup2");
            _exit(1);
        }
        close(pipefd[0]);
        close(pipefd[1]);
        executer_commande_avec_redirection(commande);
    }

    return pid;
}

int apply_command_pipe(char *commande) {
    int statut = 1;
    char *command1 = get_pipe_command1(commande);
    char *command2 = get_pipe_command2(commande);

    if (command1 == NULL || command2 == NULL) {
        fprintf(stderr, "Erreur : commande de pipe invalide\n");
    } else if (find_pipe_position(command2) != -1) {
        fprintf(stderr, "Erreur : un seul pipe par commande\n");
    } else {
        int pipefd[2];
        if (pipe(pipefd) == -1) {
            perror("pipe");
        } else {
            pid_t pid1 = lancer_cote_pipe(command1, pipefd, pipefd[1], STDOUT_FILENO);
            pid_t pid2 = -1;
            if (pid1 != -1) {
                pid2 = lancer_cote_pipe(command2, pipefd, pipefd[0], STDIN_FILENO);
            }

            close(pipefd[0]);
            close(pipefd[1]);

            // Le premier processus est attendu même si le second n'a pas pu être créé
            if (pid1 != -1) {
                attendre_processus(pid1);
            }
            if (pid2 != -1) {
                statut = attendre_processus(pid2);
            }
        }
    }

    free(command1);
    free(command2);
    return statut;
}
