#include "../src/analyse.h"
#include "../src/externe.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>
#define green(x) "\033[32m" x "\033[0m"

static void test_find_redirection_symbole(void) {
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
}

static void test_find_redirection_file(void) {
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
}

static void test_find_redirection_command(void) {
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
}

static void test_quote_handling(void) {
    char commande1[] = "echo \"Hello | World\" > output.txt";
    char commande2[] = "cat < 'input | file.txt'";

    assert(find_pipe_position(commande1) == -1);
    assert(find_pipe_position(commande2) == -1);
    assert(find_redirection_symbol(commande1) != NULL && strcmp(find_redirection_symbol(commande1), ">") == 0);
    assert(find_redirection_symbol(commande2) != NULL && strcmp(find_redirection_symbol(commande2), "<") == 0);
    assert(find_redirection_file(commande1) != NULL && strcmp(find_redirection_file(commande1), "output.txt") == 0);
    assert(find_redirection_file(commande2) != NULL && strcmp(find_redirection_file(commande2), "input | file.txt") == 0);
    char pipe_in_quotes[] = "echo \"a|b\"";
    assert(find_pipe_position(pipe_in_quotes) == -1);
    char pipe_outside_quotes[] = "echo \"a|b\" | grep \"Nov 18\"";
    assert(find_pipe_position(pipe_outside_quotes) == 11);
    char redirection_in_quotes[] = "echo \"a>b\"";
    assert(find_redirection_symbol(redirection_in_quotes) == NULL);
}

static void test_antislash(void) {
    char echappe[] = "echo \"a\\\"|b\" | cat";
    assert(find_pipe_position(echappe) == 13);
}

static void test_decouper_arguments(void) {
    char *argv[4];

    char guillemets[] = "  echo \"a  b\"c '' ";
    assert(decouper_arguments(guillemets, argv, 4) == 3);
    assert(strcmp(argv[0], "echo") == 0);
    assert(strcmp(argv[1], "a  bc") == 0);
    assert(strcmp(argv[2], "") == 0);
    assert(argv[3] == NULL);

    char limite[] = "a b c ";
    assert(decouper_arguments(limite, argv, 4) == 3);
    char trop[] = "a b c d";
    assert(decouper_arguments(trop, argv, 4) == -1);
    char ouverts[] = "echo \"abc";
    assert(decouper_arguments(ouverts, argv, 4) == -1);
    char vide[] = "   ";
    assert(decouper_arguments(vide, argv, 4) == 0);
}

static void test_statut_commande_externe(void) {
    char succes[] = "true";
    char echec[] = "sh -c 'exit 3'";
    char inexistante[] = "commande-qui-n-existe-pas";
    assert(commande_externe(succes) == 0);
    assert(commande_externe(echec) == 3);
    assert(commande_externe(inexistante) == 127);
}

int main(void) {
    test_find_redirection_symbole();
    test_find_redirection_file();
    test_find_redirection_command();
    test_quote_handling();
    test_antislash();
    test_decouper_arguments();
    test_statut_commande_externe();
    printf(green("test_externe passed!\n"));
    return 0;
}
