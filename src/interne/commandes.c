#define _POSIX_C_SOURCE 200809L
#include <pthread.h>>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include "commandes.h"
#include "structures.h"
#include "parametres.h"

#define MAX_ARGS 16

#define MAX_DIM 9

typedef struct {
    Board *board;
    Historique *hist; //dernier coup
    int n;
    char gagnant; //X, O ou 0
} Partie;

typedef struct {
    int scores[MAX_DIM];
    int meilleur;
    long long noeuds;
    double temps;
} Resultat;

static const Config DEFAUT = {7,6,6,4,16,""};
static Config cfg;
static Partie jeu;
static Resultat dernier;
static int a_stats;

static int trait_id(const Partie *p) {
    return p->n%2;
}

static char trait(const Partie *p) {
    return "XO"[p->n%2];
}

static int fini(const Partie *p) {
    return p->gagnant || check_draw(p->board);
}

static int pleine(const Board *b, int col) {
    return b->cases[0][col]!=2;
}

static void liberer(Partie *p){
    destroy_board(p->board);
    destroy_history(p->hist);
    *p = (Partie){0};
}

static int jouer(Partie *p, int col) {
    int j = trait_id(p);
    char s = trait(p);
    if (fini(p) || placer_pion(p->board, col, j) !=0) {
        return 0;
    }
    p->hist = add_to_history(p->hist, j ,col);
    p->n++;
    if (check_victory(p->board,j)) {
        p->gagnant=s;
    }
    return 1;
}

static int chercher(Board *b, int joueur, int depth, atomic_bool *stop, Resultat *r) {
    struct  timespec t0,t1;
    int best=-1;
    atomic_store(&minmax_noeuds,0);
    minmax_stop = stop;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (int c=0; c<b->cols; c++) {
        if (pleine(b,c)) {
            continue;
        }
        int row = b->rows-1;
        while (b->cases[row][c] !=2) {
            row--;
        }
        placer_pion(b,c,joueur);
        r->scores[c]= -minmax(b,1-joueur, depth-1);
        b->cases[row][c]=2;
        if (best <0 || r->scores[c] > r->scores[best] || (r->scores[c] == r->scores[best] && abs(2*c-(b->cols-1))<abs(2*best- (b->cols-1)))) {
            best =c;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    r->temps = (t1.tv_sec -t0.tv_sec) + (t1.tv_nsec-t0.tv_nsec)/1e9;
    r->noeuds = atomic_load(&minmax_noeuds);
    r->meilleur=best;
    return !atomic_load(stop);

}

static Board *copier(const Board *src) {
    Board *b = create_board(src->rows, src->cols);
    if (b) {
        for (int i=0; i<b->rows; i++) {
            memcpy(b->cases[i], src->cases[i], b->cols*sizeof(int));
        }
    }
    return b;
}

static pthread_t ia;
static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
static int ia_lancee;
static atomic_bool ia_pense, stop_ia, stop_search;

static void sur_sigint(int sig) {
    (void)sig;
    atomic_store(&stop_search,1);
}

static void annoncer_fin(const Partie *p)
{
    if (p->gagnant) printf("Partie terminée : victoire de %c\n", p->gagnant);
    else if (fini(p)) printf("Partie terminée : match nul\n");
}

static void *tache_ia(void *arg) {
    Config c = *(Config *)arg;
    free(arg);
    pthread_mutex_lock(&mtx);
    Board *copie = copier(jeu.board);
    int joueur = trait_id(&jeu);
    pthread_mutex_unlock(&mtx);
    Resultat r;

    if (copie && chercher(copie, joueur, c.depth, &stop_ia, &r)) {
        pthread_mutex_lock(&mtx);
        dernier = r;
        a_stats = 1;
        char s = trait(&jeu);
        jouer(&jeu, r.meilleur);
        if (isatty(STDIN_FILENO)) putchar('\n');
        printf("%c colonne %d\n", s, r.meilleur + 1);
        annoncer_fin(&jeu);
        atomic_store(&ia_pense, 0);
        if (isatty(STDIN_FILENO)) printf("arena-ai> ");
        fflush(stdout);
        pthread_mutex_unlock(&mtx);
    }
    atomic_store(&ia_pense, 0);
    destroy_board(copie);
    return NULL;
}

static void arreter_ia(void) {
    if (!ia_lancee){
        return;
    }
    atomic_store(&stop_ia,1);
    pthread_join(ia, NULL);
    ia_lancee=0;
}

static void lancer_ia(void)
{
    if (ia_lancee) {
        pthread_join(ia, NULL); //la précédente est finie
    }  
    ia_lancee = 0;
    Config *c = malloc(sizeof *c);
    if (!c) { 
        perror("malloc"); 
        return; 
    }
    *c = cfg;
    atomic_store(&stop_ia, 0);
    atomic_store(&ia_pense, 1);
    if (pthread_create(&ia, NULL, tache_ia, c) != 0) {
        fprintf(stderr, "erreur : impossible de lancer l'IA\n");
        atomic_store(&ia_pense, 0);
        free(c);
        return;
    }
    ia_lancee = 1;
}

//analyse des options
static int entier(const char *s, int min, int max, int *out) {
    char *fin;
    long v = strtol(s, &fin, 10);
    if (fin ==s || *fin || v<min || v>max) {
        return 0;
    }
    *out = (int)v;
    return 1;
}

//commandes internes
static void cmd_new(int argc, char **argv) {
    Config c = DEFAUT;
    if (!parametres_lire(argc, argv, &c)) {
        return;
    }
    Partie p = {.board=create_board(c.rows,c.cols)};
    if (!p.board) {
        puts("erreur : mémoire insuffisante");
        return;
    }
    for (const char *s = c.seq; *s; s++) {
        if (*s <'1'|| *s>'9'|| !jouer(&p, *s-'1')){
            printf("erreur : séquence invalide %s \n", c.seq);
            liberer(&p);
            return;
        }
    }
    arreter_ia();
    liberer(&jeu);
    cfg = c;
    jeu = p;
    a_stats =0;
    printf("Nouvelle partie : Grille %dx%d | Profondeur = %d | Workers = %d \n", c.cols, c.rows, c.depth, c.threads);
    annoncer_fin(&jeu);
}

static void cmd_config(int argc, char **argv) {
    if (argc ==1) {
        printf("cols = %d \n rows = %d \n seq = %d \n depth = %d \n threads = %d \n tt-size = %d \n", cfg.cols, cfg.rows, cfg.seq, cfg.depth, cfg.threads, cfg.tt);
        return;
    }
    Config c = cfg;
    if (parametres_lire(argc, argv, &c)) {
        cfg =c;
    }
}

static void cmd_play(int argc, char **argv) {
    int col;
    if (atomic_load(&ia_pense)) {
        puts("erreur : moteur occupé");
        return;
    }

    if (fini(&jeu)) {
        puts("erreur : partie terminée");
        return;
    }

    if (argc != 2 || !entier(argv[1], 1,jeu.board->cols, &col)) {
        puts("erreur : usage play <colonne>");
        return;
    }

    char s = trait(&jeu);
    if (!jouer(&jeu,col-1)) {
        puts("erreur : colonne pleine");
        return;
    }

    printf("%c colonne %d \n",s,col);
    if (fini(&jeu)) {
        annoncer_fin(&jeu);
    }
    else {
        lancer_ia();
    }
}

static void afficher_sequence(const Historique *h) {
    if (!h) {
        return;
    }
    afficher_sequence(h->suivant);
    printf("%d", h->colonne+1);
}

static void cmd_search(int argc, char **argv) {
    if (atomic_load(&ia_pense)) {
        puts("erreur : moteur occupé");
        return;
    }

    if (fini(&jeu)) {
        puts("erreur : partie terminée");
        return;
    }

    Config c = cfg;
    if (!parametres_lire(argc, argv, &c)) {
        return;
    }

    Resultat r;
    atomic_store(&stop_search,0);
    if (!chercher(jeu.board, trait_id(&jeu), c.depth, &stop_search, &r)) {
        puts("\nRecherche interrompue\n");
        return;
    }
    dernier=r;
    a_stats=1;
    printf("Position : Séquence ");
    afficher_sequence(jeu.hist);
    printf(" | Trait : %c | Profondeur = %d | Workers = %d \n Scores :", trait(&jeu), c.depth,c.threads);
    for (int i=0; i<jeu.board->cols;i++) {
        if (pleine(jeu.board,i)) {
            print(" c%d=--", i+1);
        }
        else {
            printf(" c%d=%d", i+1, r.scores[i]);
        }
    }
    printf("\n Meilleur : colonne %d (score %d) \n", r.meilleur+1, r.scores[r.meilleur]);
    printf("Noeuds : %lld, | Temps : %.3f s | %.2f Mn/s \n", r.noeuds, r.temps, r.temps>0? r.noeuds/r.temps/1e6 : 0.0);
}

static int afficher_coups(const Historique *h) {
    if (!h) {
        return;
    }
    int i = afficher_coups(h->suivant)+1;
    printf("%d. %c colonne %d \n", i , "XO"[h->joueur], h->colonne+1);
    return i;
}

static void cmd_moves(void) {
    afficher_coups(jeu.hist);
}

static void cmd_status(void) {
    printf("Configuration : Grille %dx%d | Profondeur = %d | Workers = %d \n", jeu.board->cols, jeu.board->rows, cfg.depth, cfg.threads);
    printf("Progression   : %d coups joués (Séquence : ", jeu.n, jeu.n>1? "s" : "");
    afficher_sequence(jeu.hist);
    printf(")\n");
    printf("Trait actuel  : Joueur %c (%s)\n", trait(&jeu), trait(&jeu)=="O"? "IA" : "Humain");
    if (atomic_load(&ia_pense)) {
        puts("Moteur IA   : RECHERCHE EN COURS (Thread actif)\n");
    }
    else {
        puts(fini(&jeu) ? "Moteur IA   : PARTIE TERMINEE" : "Moteur IA   : EN ATTENTE");
    }
}

static void cmd_board(void) {
    for (int c =0;c<jeu.board->cols;c++) {
        printf("%s%d", c? " " : "", c+1);
    }
    putchar("\n");
    print_board(jeu.board);
}

static void cmd_stats(void) {
    if (!a_stats) {
        puts("Aucune recherche effectuée");
        return;
    }
    printf("Noeufs ! %lld | Temps : %.3f s \n", dernier.noeuds, dernier.temps);
}

static void cmd_bench(void) {
    if (atomic_load(&ia_pense)) {
        puts("erreur : moteur occupé");
        return;
    }

    if (fini(&jeu)) {
        puts("erreur : partie terminée");
        return;
    }

    atomic_store(&stop_search,0);
    for (int w=1; w<8; w*=2) {
        Resultat r;
        if (!chercher(jeu.board, trait_id(&jeu), cfg.depth, &stop_search, &r)) {
            break;
        }
        printf("Workers = %d | Temps : %.3f s \n", w, r.temps);
    } 
}

static const struct {
    const char *nom, *syntaxe, *detail;
} AIDE[] = {
    {"new", "new [options]", "Nouvelle partie. --cols=4-9 (7), --rows=4-9 (6), --seq=chiffres (vide), --depth=1-40 (6), --threads=1-64 (4), --tt-size=0-1024 (16)"},
    {"config", "config [options]", "Affiche ou modifie : --depth=1..40 (6), --threads=1..64 (4), --tt-size=0..1024 (16)"},
    {"play", "play <colonne>", "Joue un coup. colonne : 1 à C"},
    {"search", "search [--depth=D] [--threads=N]", "Analyse sans jouer. D : 1..40, N : 1..64 (défaut : configuration courante)"},
    {"moves", "moves", "Historique des coups. Aucun argument"},
    {"status", "status", "État de la partie. Aucun argument"},
    {"board", "board", "Affiche le plateau. Aucun argument"},
    {"stats", "stats", "Métriques de la dernière recherche. Aucun argument"},
    {"bench", "bench [options]", "Temps de recherche avec 1, 2, 4 et 8 workers. Aucune option pour l'instant"},
    {"help", "help [commande]", "Aide. commande : nom d'une commande interne (défaut : toutes)"},
    {"quit", "quit", "Quitte le minishell. Aucun argument"},
};

#define NB_AIDE (sizeof AIDE/sizeof *AIDE) 

static void cmd_help(int argc, char **argv) {
    for (size_t i = 0; i<NB_AIDE; i++) {
        if (argc ==1) {
            puts(AIDE[i].syntaxe);
        }
        else if (!strcmp(argv[1], AIDE[i].nom)){
            printf("%s \n %s \n", AIDE[i].syntaxe,AIDE[i].detail);
            return;
        }
    }
    if (argc > 1) {
        printf("erreur : commande inconnue %s \n", argv[1]);
    }
}

void commandes_init(void) {
    struct sigaction sa = {0};
    sa.sa_handler = sur_sigint;
    sa.sa_flags = SA_RESTART;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
    cfg = DEFAUT;
    jeu = (Partie){.board=create_board(cfg.rows, cfg.cols)};
    if (!jeu.board) {
        perror("create_board");
        exit(EXIT_FAILURE);
    }
}

void commandes_fi(void) {
    arreter_ia();
    liberer(&jeu);
}

int commande_interne(const char *ligne) {
    char copie[256];
    char *argv[MAX_ARGS];
    char *reste;
    int argc =0;
    snprintf(copie, sizeof copie, "%s", ligne);
    for (char *t = strtok_r(copie, " \t", &reste); t&& argc<MAX_ARGS; t = strtok_r(NULL, " \t", &reste)) {
        argv[argc++] =t;
    }
    
    if (argc==0) {
        return 1;
    }
    
    size_t i=0;
    while (i<NB_AIDE && strcmp(argv[0], AIDE[i].nom)) {
        i++;
    }

    if (i==NB_AIDE) {
        return 0;
    }

    if (!strcmp(argv[0], "quit")) {
        return -1;
    }

    if (!strcmp(argv[0], "new")) {
        cmd_new(argc, argv);
        return 1;
    }

    pthread_mutex_lock(&mtx);
    if (!strcmp(argv[0], "config")) {
        cmd_config(argc, argv);
    }

    else if (!strcmp(argv[0], "moves")) {
        cmd_moves();
    }

    else if (!strcmp(argv[0], "status")) {
        cmd_status();
    }

    else if (!strcmp(argv[0], "board")) {
        cmd_board();
    }

    else if (!strcmp(argv[0], "stats")) {
        cmd_stats();
    }

    else if (!strcmp(argv[0], "help")) {
        cmd_help(argc, argv);
    }

    pthread_mutex_unlock(&mtx);
    if (!strcmp(argv[0], "play")) {
        cmd_play(argc,argv);
    }

    else if (!strcmp(argv[0], "search")) {
        cmd_search(argc,argv);
    }
    
    else if (!strcmp(argv[0], "bench")) {
        cmd_bench();
    }

    return 1;
}