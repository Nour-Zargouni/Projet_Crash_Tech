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

void incrementerStats(StatsUsagers stats[], int type_usager, int genre);

Chainon* insertCroissant(Chainon* pliste, int age, int genre, int type_usager);

int calculerTotalTranche(Compteurs* compteurs);

void afficherBarre(float pourcentage, const char* nom, const char* couleur)

void afficherStatsTranche(Compteurs* compteurs, int choix, int filtre_genre, int filtre_type, int intervalle);
	
void afficherPyramideIntersection(Chainon* pliste, int choix, int filtre_genre, int filtre_type, int intervalle, Compteurs* compteurs);

void menu(Chainon* pliste, int* choix, int* filtre_genre, int* filtre_type, int* intervalle);

void libererListe(Chainon* pliste);

void afficheListe(Chainon *pliste);




