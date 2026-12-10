#include "biblio.h"

typedef struct{
	int year; 
	int nb_total_accident; 
	int indemne; 
	int mort; 
	int blesse_leger; 
	int blesse_grave; 
}Annee; 

void initialiserTab(Annee tab[]);
void afficherAccueil1(); 
void afficherBilan1(Annee tab[], int indice, int x); 
void lancerYearData(const char* nom_fichier);

