#include <stdio.h>
#include "parametres.h"

int parametres_lire(int argc, char **argv, Config *c){
    (void)c;
    if (argc==1) {
        return 1;
    }
    printf("param %s pas encore géré \n", argv[0]);
    return 0;
}