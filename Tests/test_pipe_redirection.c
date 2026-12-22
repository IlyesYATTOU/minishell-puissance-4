#include "../src/externe.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static int lire_fichier(const char *chemin, char *contenu, size_t taille) {
    FILE *fichier = fopen(chemin, "r");
    if (fichier == NULL) {
        return 0;
    }

    size_t longueur = fread(contenu, 1, taille - 1, fichier);
    contenu[longueur] = '\0';
    fclose(fichier);
    return 1;
}

int main(void) {
    char contenu[256];

    assert(apply_command_redirection("echo sortie-redirection > test_output.txt") == 0);
    assert(lire_fichier("test_output.txt", contenu, sizeof(contenu)));
    assert(strstr(contenu, "sortie-redirection") != NULL);

    FILE *entree = fopen("test_input.txt", "w");
    assert(entree != NULL);
    fputs("entree-redirection\n", entree);
    fclose(entree);
    assert(apply_command_redirection("cat < test_input.txt") == 0);

    char pipe_commande[] = "printf 'alpha\\nbeta\\n' | grep beta";
    assert(apply_command_pipe(pipe_commande) == 0);

    char pipe_redirection[] =
        "printf 'donnee-pipe-redirection\\n' | grep pipe > test_pipe_output.txt";
    assert(apply_command_pipe(pipe_redirection) == 0);
    assert(lire_fichier("test_pipe_output.txt", contenu, sizeof(contenu)));
    assert(strstr(contenu, "donnee-pipe-redirection") != NULL);

    // Syntaxes non prises en charge : refusées sans créer de fichier
    assert(apply_command_redirection("echo x >> test_refus.txt") != 0);
    assert(apply_command_redirection("echo x > test_refus.txt y") != 0);
    assert(apply_command_redirection("cat < test_input.txt > test_refus.txt") != 0);
    assert(apply_command_redirection("echo x >") != 0);
    assert(!lire_fichier("test_refus.txt", contenu, sizeof(contenu)));
    assert(!lire_fichier("> test_refus.txt", contenu, sizeof(contenu)));
    assert(!lire_fichier("test_refus.txt y", contenu, sizeof(contenu)));
    assert(apply_command_pipe("echo a | cat | cat") != 0);
    assert(apply_command_pipe("echo a | commande-qui-n-existe-pas") == 127);

    remove("test_output.txt");
    remove("test_input.txt");
    remove("test_pipe_output.txt");

    printf("\033[32mtest_pipe_redirection passed!\033[0m\n");
    return 0;
}
