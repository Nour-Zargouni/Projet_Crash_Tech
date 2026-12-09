// faire un buffer

#include<stdio.h>
#include<stdlib.h>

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
	long long accident_id; // Clé unique qui combine année et ID collision
	struct arbre* fg;
	struct arbre* fd; 
	int eq;
}Arbre; 

typedef Arbre* pArbre;

pArbre creationArbre(long long accident_id){ // Alloue et initialise un nouveau nœud de l'AVL pour un accident donné
	pArbre n=malloc(sizeof(Arbre)); 
	if(n==NULL){
	    printf("Erreur allocation memoire\n");
		exit(1); 
	}
	n->accident_id=accident_id; 
	n->liste_vehicule=NULL; 
	n->fg=NULL; 
	n->fd=NULL; 
	n->eq=0; 
	return n;
}


int max(int a, int b, int c){ // Renvoie la plus grande valeur parmi trois entiers 
    int max=a;
    if(b>max){
        max=b;
    }
    if(c>max){
        max=c;
    }
    return max;
}

int min(int a, int b, int c){ // Renvoie la plus petite valeur parmi trois entiers
    int min=a;
    if(b<min){
        min=b;
    }
    if(c<min){
        min=c;
    }
    return min;
}

pArbre rotationDroite(pArbre a){ // rotation droite autour du nœud 'a' pour rétablir l'équilibre de l'AVL
	int eq_a, eq_p; 
	pArbre pivot=a->fg; 
	a->fg=pivot->fd;
	pivot->fd=a; 
	eq_a=a->eq; 
	eq_p=pivot->eq; 
	a->eq=eq_a-min(eq_p, 0, 0)+1; 
	pivot->eq=max(eq_a+2, eq_a+(eq_p+2), eq_p+1); 
	a=pivot; 
	return a;  
}

pArbre rotationGauche(pArbre a){ // rotation gauche autour du nœud 'a' pour rétablir l'équilibre de l'AVL
	int eq_a, eq_p; 
	pArbre pivot=a->fd; 
	a->fd=pivot->fg;
	pivot->fg=a; 
	eq_a=a->eq; 
	eq_p=pivot->eq; 
	a->eq=eq_a-max(eq_p, 0, 0)-1; 
	pivot->eq=min(eq_a-2, eq_a+(eq_p-2), eq_p-1); 
	a=pivot; 
	return a;  
}

pArbre doubleRotationDroite(pArbre a){ // double rotation droite pour corriger un déséquilibre en "coude" à gauche
	a->fg=rotationGauche(a->fg); 
	a=rotationDroite(a); 
	return a; 
}

pArbre doubleRotationGauche(pArbre a){ // double rotation gauche pour corriger un déséquilibre en "coude" à droite
	a->fd=rotationDroite(a->fd); 
	a=rotationGauche(a); 
	return a; 
}

pArbre equilibrage(pArbre a){ // Vérifie l'équilibre et applique la rotation adaptée
	if(a->eq==-2){
		if(a->fg->eq==1){
			a=doubleRotationDroite(a); 
		}
		else{
			a=rotationDroite(a); 
		}
	}
	else if(a->eq==2){
		a=a->fd->eq==-1? doubleRotationGauche(a) : rotationGauche(a); 
	}
	return a; 
}

pArbre insertAVL_rec(pArbre a, long long accident_id, int* h) { //// Insère un accident dans l'AVL grâce à sa clé 'accident_id' et rééquilibre l'arbre si besoin
    if (a == NULL) {
        *h = 1; // // 'h' indique si la hauteur du sous-arbre courant a augmenté (1) ou non (0)
        return creationArbre(accident_id);
    }

    if (accident_id < a->accident_id) {
        a->fg = insertAVL_rec(a->fg, accident_id, h);
        if (*h != 0) {
            *h = -(*h);
        }
    } else if (accident_id > a->accident_id) {
        a->fd = insertAVL_rec(a->fd, accident_id, h);
    } else {
        *h = 0;
        return a;
    }

    if (*h != 0) {
        a->eq += *h;
        a = equilibrage(a);
        if (a->eq == 0) {
            *h = 0;
        } else {
            *h = 1;
        }
    }

    return a;
}

pArbre rechercherAccident(pArbre a, long long accident_id) { // Recherche un accident dans l'AVL à partir de sa clé unique 'accident_id'
    while (a != NULL) {
        if (accident_id < a->accident_id) {
            a = a->fg; 
        } else if (accident_id > a->accident_id) {
            a = a->fd;
        } else {
            return a;  // Accident trouvé : on renvoie son adresse
        }
    }
    return NULL; // Aucun accident trouvé avec cet identifiant
}

Vehicule* creationVehicule(int vehicule_id, int type_trajet) { // Alloue dynamiquement un nouveau maillon Vehicule et initialise ses champs
    Vehicule* v=malloc(sizeof(Vehicule));
    if (v==NULL) {
        printf("Erreur allocation memoire vehicule\n");
        exit(4);
    }
    v->vehicule_id=vehicule_id;
    v->type_trajet=type_trajet;
    v->liste_victime=NULL;
    v->suivant=NULL;       
    return v;
}

Vehicule* AjouterVehicule(pArbre accident, int vehicule_id, int type_trajet) { // Recherche un véhicule par son identifiant dans l'accident ; s'il existe déjà, le renvoie sans doublon, sinon le crée et l'insère en tête de la liste des véhicules de l'accident.
    while(p1!=NULL){
        if(p1->vehicule_id==vehicule_id){
            return p1; // Le véhicule existe déjà dans cet accident
        }
        p1=p1->suivant;
    }
    // Le véhicule n'était pas encore dans la liste: on le crée et on l'insère en tête
    Vehicule* nouveau=creationVehicule(vehicule_id, type_trajet);
    nouveau->suivant=accident->liste_vehicule;
    accident->liste_vehicule = nouveau;
    return nouveau;
}

Victime* creationVictime(int age, int type_victime, int severite, int genre) { // Alloue dynamiquement un nouveau maillon Victime et initialise ses champs
    Victime* vic=malloc(sizeof(Victime));
    if (vic==NULL) {
        printf("Erreur allocation memoire victime\n");
        exit(1);
    }
    vic->age=age;
    vic->type_victime=type_victime;
    vic->severite=severite;
    vic->genre=genre;
    vic->suivant=NULL;
    return vic;
}

void ajouterVictime(Vehicule* vehicule, int age, int type_victime, int severite, int genre) { // Crée une nouvelle victime et l'insère en tête de la liste chaînée des victimes du véhicule
    Victime* nouvelle=creationVictime(age, type_victime, severite, genre);
    nouvelle->suivant=vehicule->liste_victime;
    vehicule->liste_victime=nouvelle;
}

int main(int argc, char** argv){
	if(argc!=3){ // ajt des securités pour verifier que ce qu'on ecrit quand on execute est juste 
		printf("erreur dans le nombre d'argument"); 
		exit(1); 
	}
	pArbre pliste=NULL; // Initialisation d'un AVL vide
	FILE* fi=fopen(argv[2], "r"); // faire ca dans les autres modes 
	if(fi==NULL){
		printf("erreur ouverture fichier");
		exit(2); 
	}
	
	int a,b,c,d,e,f,g,h,i; // Variables correspondant aux colonnes lues sur chaque ligne du CSV (rajt dans les autres modes)
	char temp[1000]; 
	if (fgets(temp, 999, fi)==NULL) { // faire ça dans les autres modes 
        printf("Erreur : fichier vide ou illisible\n");
        fclose(fi);
        exit(3);
    }
	int j=0; // Indicateur de variation de hauteur utilisé par l'insertion AVL
	while(fscanf(fi, "%d;%d;%d;%d;%d;%d;%d;%d;%d",&a,&b,&c,&d,&e,&f,&g,&h,&i)==9){
		 long long accident_id = (long long)a*100000000LL+(long long)b; // Clé unique combinant l'année et le collision_id
		 pliste=insertAVL_rec(pliste, accident_id, &j);
		 pArbre accident = rechercherAccident(pliste, accident_id); //récupération du noeud
		 if (accident!=NULL) {
			Vehicule* v=AjouterVehicule(accident, c, i);
		    int age;
            int calcul_age=a-h;
            if (h>0 && a-h>=0 && calcul_age<=130) {
                age=a-h;
            }
            else{
                age=-1; // Age non renseigné ou incoherent
            }
			ajouterVictime(v, age, e, f, g);
		}
	}
	fclose(fi); 
	// menu 
	// affichage 
	//liberation memoire
	return 0; 
}



