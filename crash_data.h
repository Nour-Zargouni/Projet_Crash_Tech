#include"biblio.h"

typedef struct victime{ // Représente une victime associé à un véhicule (maillon d'une liste chainée de victimes)
	int age; // Age=-1 si absent ou incohérent
	int type_victime; 
	int severite; 
	int genre; 
	struct victime* suivant; 
}Victime; 

typedef struct vehicule{ // Représente un véhicule impliqué dans un accident (maillon d'une liste chaînée de véhicules)
	Victime* liste_victime; // Pointeur vers la tête de la liste des victimes de ce véhicule
	int vehicule_id; 
	int type_trajet; 
	struct vehicule* suivant;
}Vehicule;

typedef struct arbre{ // Représente un nœud de l'AVL correspondant à un accident unique
	Vehicule* liste_vehicule; // Pointeur vers la tête de la liste chaînée des véhicules de cet accident
	long long accident_id; // Clé unique qui combine année et collision_id
	struct arbre* fg;
	struct arbre* fd; 
	int eq;
}Arbre; 

typedef Arbre* pArbre;

pArbre creationArbre(long long accident_id);

int max(int a, int b, int c);  

int min(int a, int b, int c); 

pArbre rotationDroite(pArbre a); 

pArbre rotationGauche(pArbre a); 

pArbre doubleRotationDroite(pArbre a); 

pArbre doubleRotationGauche(pArbre a); 

pArbre equilibrage(pArbre a); 

pArbre insertAVL_rec(pArbre a, long long accident_id, int* h);

pArbre rechercherAccident(pArbre a, long long accident_id);

Vehicule* creationVehicule(int vehicule_id, int type_trajet); 

Vehicule* AjouterVehicule(pArbre pliste, int vehicule_id, int type_trajet); 

Victime* creationVictime(int age, int type_victime, int severite, int genre); 

void ajouterVictime(Vehicule* vehicule, int age, int type_victime, int severite, int genre); 

void afficherVictime(Vehicule* v); 

void afficherAccident(pArbre pliste, long long accident_id); 

void menu2(pArbre pliste);

void libererVictime(Victime* vic); 

void libererVehicule(Vehicule* v); 

void libererAvl(pArbre pliste); 

void lancerCrashData(const char* nom_fichier);
