#include<stdio.h>
#include<stdlib.h>
#define VIOLET "\033[35m"// code couleur ANSI
#define VERT "\033[32m"
#define JAUNE "\033[33m"
#define RESET "\033[0m"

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
}Chainon; // stocke les stats d'un âge précis 

// Structure permettant de stocker temporairement les statistiques cumulées pour une tranche d'âge et de mémoriser la tranche actuellement traitée lors du parcours récursif de la liste chaînée.
typedef struct {
	StatsUsagers stats_par_genre[3]; 
	int tranche_actuelle; // Début de la tranche actuellement traitée
} Compteurs;

Chainon* creationChainon(int age); // fonction qui permet de créer un chainon contenant un tableau où chaque case correspond à un genre

void incrementerStats(StatsUsagers stats[], int type_usager, int genre); // procédure permettant d'incrémenter les types d'usagers en fonction de leur genre

Chainon* insertCroissant(Chainon* pliste, int age, int genre, int type_usager); // permet d'insérer chaque chaînon correspondant à un age dans l'ordre croisant pour facilité l'affichage de la pyramide des âges
   // liste vide ou âge plus petit que la tête de liste

int calculerTotalTranche(Compteurs* compteurs); // fonction qui calcule le nombre total d'impliqués dans un tranche d'âge 


void afficherBarre(float pourcentage, const char* nom, const char* couleur)

void afficherStatsTranche(Compteurs* compteurs, int choix, int filtre_genre, int filtre_type, int intervalle);
	
void afficherPyramideIntersection(Chainon* pliste, int choix, int filtre_genre, int filtre_type, int intervalle, Compteurs* compteurs);  //parcourt récursivement la liste chaînée, regroupe les statistiques par tranche d'âge et déclenche leur affichage.
	

void menu(Chainon* pliste, int* choix, int* filtre_genre, int* filtre_type, int* intervalle); // pn utilise des pointeurs afin de récupérer les valeurs renseigné pour les utiliser dans affichePyramide

void libererListe(Chainon* pliste); // procédure permettant de libérer la mémoire alloué

void afficheListe(Chainon *pliste);





