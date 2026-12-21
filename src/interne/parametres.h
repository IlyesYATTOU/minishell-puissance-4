#ifndef PARAMETRES_H
#define PARAMETRES_H

typedef struct {
    int cols;
    int rows;
    int depth;
    int threads;
    int tt; 
    char seq[96];
} Config;

int parametres_lire(int argc, char **argv, Config *c);

#endif