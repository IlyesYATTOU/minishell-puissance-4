#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>

#define ENTREE "test_entree.txt"

/** Donne le texte à ./main par un fichier et récupère sa sortie (stdout et stderr). */
static void lancer(const char *texte, char *sortie, size_t taille) {
    FILE *entree = fopen(ENTREE, "w");
    assert(entree != NULL);
    fputs(texte, entree);
    fclose(entree);

    FILE *shell = popen("./main < " ENTREE " 2>&1", "r");
    assert(shell != NULL);
    size_t longueur = fread(sortie, 1, taille - 1, shell);
    sortie[longueur] = '\0';
    int statut = pclose(shell);
    remove(ENTREE);
    assert(WIFEXITED(statut) && WEXITSTATUS(statut) == 0);
}

int main(void) {
    char sortie[4096];

    lancer("echo bonjour | wc -c\nquit\necho apres-quit\n", sortie, sizeof(sortie));
    assert(strstr(sortie, "arena-ai> 8\n") != NULL);
    assert(strstr(sortie, "apres-quit") == NULL);

    // Une commande inexistante est signalée et n'arrête pas l'interpréteur
    lancer("commande-qui-n-existe-pas\necho suite\n", sortie, sizeof(sortie));
    assert(strstr(sortie, "commande-qui-n-existe-pas: ") != NULL);
    assert(strstr(sortie, "suite") != NULL);

    // Une commande externe qui commence par « new » n'est pas la commande « new »
    lancer("new-commande-inexistante\n", sortie, sizeof(sortie));
    assert(strstr(sortie, "new-commande-inexistante: ") != NULL);

    // Les commandes de jeu sont reconnues avec leurs arguments et les espaces ignorés
    lancer("new --cols=5\nplay 3\n   \n  quit  \necho apres-quit\n", sortie, sizeof(sortie));
    assert(strcmp(sortie, "arena-ai> arena-ai> arena-ai> arena-ai> ") == 0);

    // La fin d'une ligne trop longue ne doit pas être exécutée
    char ligne[400];
    memset(ligne, ' ', 255);
    strcpy(ligne + 255, "echo RESTE\necho suite\n");
    lancer(ligne, sortie, sizeof(sortie));
    assert(strstr(sortie, "trop longue") != NULL);
    assert(strstr(sortie, "RESTE") == NULL);
    assert(strstr(sortie, "suite") != NULL);

    // Une ligne de 255 caractères exactement est acceptée
    memset(ligne, ' ', 255);
    memcpy(ligne, "echo", 4);
    strcpy(ligne + 252, "fin\n");
    lancer(ligne, sortie, sizeof(sortie));
    assert(strstr(sortie, "fin") != NULL);
    assert(strstr(sortie, "trop longue") == NULL);

    printf("\033[32mtest_interpreteur passed!\033[0m\n");
    return 0;
}
