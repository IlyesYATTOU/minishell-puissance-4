#include "./../src/externe.h"
#include "test_externe.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#define green(x) "\033[32m" x "\033[0m"

int test_find_redirection_symbole() {
    char commande1[] = "ls > output.txt";
    char commande2[] = "cat < input.txt";
    char commande3[] = "echo Hello World";
    char commande4[] = "grep 'pattern' file.txt > result.txt";

    char *result1 = find_redirection_symbol(commande1);
    char *result2 = find_redirection_symbol(commande2);
    char *result3 = find_redirection_symbol(commande3);
    char *result4 = find_redirection_symbol(commande4);

    assert(result1 != NULL && strcmp(result1, ">") == 0);
    assert(result2 != NULL && strcmp(result2, "<") == 0);
    assert(result3 == NULL);
    assert(result4 != NULL && strcmp(result4, ">") == 0);
    return 0; // All tests passed
}

int test_find_redirection_file() {
    char commande1[] = "ls > output.txt";
    char commande2[] = "cat < input.txt";
    char commande3[] = "echo Hello World";
    char commande4[] = "grep 'pattern' file.txt > result.txt";

    char *result1 = find_redirection_file(commande1);
    char *result2 = find_redirection_file(commande2);
    char *result3 = find_redirection_file(commande3);
    char *result4 = find_redirection_file(commande4);

    assert(result1 != NULL && strcmp(result1, "output.txt") == 0);
    assert(result2 != NULL && strcmp(result2, "input.txt") == 0);
    assert(result3 == NULL);
    assert(result4 != NULL && strcmp(result4, "result.txt") == 0);
    return 0; // All tests passed
}

int test_find_redirection_command() {
    char commande1[] = "ls > output.txt";
    char commande2[] = "cat < input.txt";
    char commande3[] = "echo Hello World";
    char commande4[] = "grep 'pattern' file.txt > result.txt";
    char commande5[] = "ls | grep .c > result.txt";

    char *result1 = find_redirection_command(commande1);
    char *result2 = find_redirection_command(commande2);
    char *result3 = find_redirection_command(commande3);
    char *result4 = find_redirection_command(commande4);
    char *result5 = find_redirection_command(commande5);

    assert(result1 != NULL && strcmp(result1, "ls") == 0);
    assert(result2 != NULL && strcmp(result2, "cat") == 0);
    assert(result3 == NULL);
    assert(result4 != NULL && strcmp(result4, "grep 'pattern' file.txt") == 0);
    assert(result5 != NULL && strcmp(result5, "grep .c") == 0);
    return 0; // All tests passed
}

int main() {
    test_find_redirection_symbole();
    test_find_redirection_file();
    test_find_redirection_command();
    printf(green("test_externe passed!\n"));
    return 0;
}