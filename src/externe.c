#define _POSIX_C_SOURCE 200809L
#include "externe.h"
#include "analyse.h"
#include <errno.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int attendre_processus(pid_t pid) {
    int status;
    while (waitpid(pid, &status, 0) == -1) {
        if (errno != EINTR) {
            perror("waitpid");
            return 1;
        }
    }

    if (WIFSIGNALED(status)) {
        return 128 + WTERMSIG(status);
    }
    return WEXITSTATUS(status);
}

int commande_externe(char *commande) {
    char *argv[MAX_ARGUMENTS];
    if (decouper_arguments(commande, argv, MAX_ARGUMENTS) <= 0) {
        return 1;
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        execvp(argv[0], argv);
        perror(argv[0]);
        _exit(127);
    }

    return attendre_processus(pid);
}
