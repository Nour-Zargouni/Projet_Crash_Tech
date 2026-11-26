int<stdio.h>
int<stdlib.h>


  typedef struct{ // Stocke les compteurs pour chaque type d'usager impliqué dans l'accident 
    int conducteur;
    int passager;
    int pieton;
}StatsUsagers; 

typedef struct chainon{ // nb d'âges pas connu donc liste chainée + pratique 
    int age; 
    /* tableau de stats par genre pour pouvoir avoir l'interectionnalité de l'âge et du type d'usager si demandé
    indice 1: homme
    indice 2: femme
    indice 0: non révélé */
    StatsUsagers stats_par_genre[3]; //ex: stats_par_genre[1].passager= hommes qui sont passagers
    struct chainon* suivant; 
}Chainon; 
