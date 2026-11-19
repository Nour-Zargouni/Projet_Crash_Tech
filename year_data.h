#include<stdio.h>
#include<stdlib.h>

typedef struct{
	int year; 
	int nb_total_accident; 
	int indemne; 
	int mort; 
	int blesse_leger; 
	int blesse_grave; 
}Annee; 

void initialiserTab(Annee tab[]);

