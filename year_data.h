#ifndef YEAR_DATA_H
#define YEAR_DATA_H
#include "biblio.h"

typedef struct{
	int year; 
	int nb_total_accident; 
	int indemne; 
	int mort; 
	int blesse_leger; 
	int blesse_grave; 
}Annee; 
void viderBuffer();
void initialiserTab(Annee tab[]);
void lancerYearData(const char* nom_fichier);
#endif
