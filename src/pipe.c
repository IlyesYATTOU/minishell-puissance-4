#define _POSIX_C_SOURCE 200809L
#include "externe.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int find_pipe_position(char *commande) {
    if (commande == NULL) {
        return -1;
    }

    for (int i = 0; commande[i] != '\0'; i++) {
        if (commande[i] == '|') {
            return i;
        }
    }

    return -1;
}

char* get_pipe_command1(char *commande) {
    int pipe_position = find_pipe_position(commande);
    if (pipe_position == -1) {
        return NULL;
    }

    char *command1 = (char *)malloc(pipe_position + 1);
    if (command1 == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    strncpy(command1, commande, pipe_position);
    command1[pipe_position] = '\0';

    return command1;
}

char* get_pipe_command2(char *commande) {
    int pipe_position = find_pipe_position(commande);
    if (pipe_position == -1) {
        return NULL;
    }

    char *command2 = strdup(commande + pipe_position + 1);
    if (command2 == NULL) {
        perror("strdup");
        exit(EXIT_FAILURE);
    }

    return command2;
}

static void executer_commande_pipe(char *commande) {
    char *argv[64];
    char *token;
    size_t argc = 0;

    token = strtok(commande, " \t\n");
    while (token != NULL && argc < 63) {
        argv[argc++] = token;
        token = strtok(NULL, " \t\n");
    }

    if (token != NULL || argc == 0) {
        fprintf(stderr, "Commande invalide ou trop longue\n");
        _exit(1);
    }

    argv[argc] = NULL;
    execvp(argv[0], argv);

    perror("execvp");
    _exit(127);
}

int apply_command_pipe(char *commande) {
    char *command1 = get_pipe_command1(commande);
    char *command2 = get_pipe_command2(commande);

    if (command1 == NULL || command2 == NULL) {
        fprintf(stderr, "Erreur : commande de pipe invalide\n");
        free(command1);
        free(command2);
        return 1;
    }

    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        free(command1);
        free(command2);
        return 1;
    }

    pid_t pid1 = fork();
    if (pid1 == -1) {
        perror("fork");
        close(pipefd[0]);
        close(pipefd[1]);
        free(command1);
        free(command2);
        return 1;
    }

    if (pid1 == 0) {
        if (dup2(pipefd[1], STDOUT_FILENO) == -1) {
            perror("dup2");
            _exit(1);
        }

        close(pipefd[0]);
        close(pipefd[1]);
        executer_commande_pipe(command1);
    }

    pid_t pid2 = fork();
    if (pid2 == -1) {
        perror("fork");
        close(pipefd[0]);
        close(pipefd[1]);
        free(command1);
        free(command2);
        return 1;
    }

    if (pid2 == 0) {
        if (dup2(pipefd[0], STDIN_FILENO) == -1) {
            perror("dup2");
            _exit(1);
        }

        close(pipefd[0]);
        close(pipefd[1]);
        executer_commande_pipe(command2);
    }

    close(pipefd[0]);
    close(pipefd[1]);

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

    free(command1);
    free(command2);
    return 0;
}
