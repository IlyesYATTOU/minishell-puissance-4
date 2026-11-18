#include "externe.h"
#include <ctype.h>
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

static char *redirection_position(char *commande) {
    if (commande == NULL) {
        return NULL;
    }

    while (*commande != '\0') {
        if (*commande == '>' || *commande == '<') {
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

    position[1] = '\0';
    return position;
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