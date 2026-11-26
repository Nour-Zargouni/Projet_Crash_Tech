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


Chainon* creationChainon(int age); // fonction qui permet de créer un chainon contenant un tableau où chaque case correspond à un genre
   
int existeAge(Chainon* pliste, int age);// va permettre de renseigner à l'utilisateur si l'âge qu'il cherche existe ou non 
  
void incrementerStats(StatsUsagers stats[], int type_usager, int genre);// procédure permettant d'incrémenter les types d'usagers en fonction de leur genre

Chainon* insertCroissant(Chainon* pliste, int age, int genre, int type_usager); // permet d'insérer chaque chaînon correspondant à un age dans l'ordre croisant pour facilité l'affichage de la pyramide des âges

void afficherPyramideIntersection(Chainon* pliste, int choix, int filtre_genre, int filtre_type); 

void menu(Chainon* pliste, int* choix, int* filtre_genre, int* filtre_type); // pn utilise des pointeurs afin de récupérer les valeurs renseigné pour les utiliser dans affichePyramide
	
void libererListe(Chainon* pliste); // procédure permettant de libérer la mémoire alloué
  
void afficheListe(Chainon *pliste);
	


