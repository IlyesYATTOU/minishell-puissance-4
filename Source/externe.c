#include "externe.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int commande_externe(char *commande) {
    char *argv[64];
    char *token;
    size_t argc = 0;

    token = strtok(commande, " \t\n");
    while (token != NULL && argc < sizeof(argv) / sizeof(argv[0]) - 1) {
        argv[argc++] = token;
        token = strtok(NULL, " \t\n");
    }

    if (token != NULL) {
        fprintf(stderr, "Erreur : commande trop longue\n");
        return 1;
    }

    if (argc == 0) {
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