// buffer avant chque scanf
// si pas de victimes afficher juste 0
// faire une boucle pour redemander a l'utilisateur (il quitte quand il appuiesur 0)
// verifier qu'on a pas ecrit n'importe quoi pour les != argv
// faire un .h pour les bibli et on enleve les bibli de tt les autres .h 
// rajt securité pour le fichier 
// faire en sorte que quand on ecrit n'importe quoi quand on execute ca fasse pas une erreur de segmentation (saisissez l'année que vous voulez consulter: ukjh g i Erreur de segmentation) 


#include<stdio.h>
#include<stdlib.h>
#include <string.h>

void viderBuffer() { // Vide le buffer d'entrée (stdin) en lisant et ignorant tous les caractères restants
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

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
    while (a!=NULL) {
        if(accident_id<a->accident_id) {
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

Vehicule* AjouterVehicule(pArbre pliste, int vehicule_id, int type_trajet) {
    Vehicule* p1=pliste->liste_vehicule;
    while(p1!=NULL) {
        if (p1->vehicule_id==vehicule_id) {
            return p1; // Le véhicule existe déjà dans cet accident
        }
        p1=p1->suivant;
    }
    // Le véhicule n'était pas encore dans la liste : on le crée et on l'insère en tête
    Vehicule* nouveau=creationVehicule(vehicule_id, type_trajet);
    nouveau->suivant=pliste->liste_vehicule;
    pliste->liste_vehicule=nouveau;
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
    Victime* n=creationVictime(age, type_victime, severite, genre);
    n->suivant=vehicule->liste_victime;
    vehicule->liste_victime=n;
}





void afficherVictime(Vehicule* v) { // Affiche toutes les victimes associées à un véhicule
    Victime* vic=v->liste_victime;
    int num=1;
    if(vic==NULL){
        printf("\tAucune victime enregistree pour ce vehicule.\n");
        return;
    }
    while(vic!=NULL) {
        printf("\t- Victime %d : ", num);
        if(vic->age!=-1) {
            printf("%d ans, ", vic->age);
        } 
        else{
            printf("age non renseigne, ");
        }
        switch(vic->genre){
            case 1: printf("Homme, "); 
            break;
            case 2: printf("Femme, ");
            break;
            default: printf("genre non renseigne, "); 
            break;
        }
        switch(vic->severite){
            case 1: printf("Indemne"); 
            break;
            case 2: printf("Tue"); 
            break;
            case 3: printf("Blesse grave"); 
            break;
            case 4: printf("Blesse leger"); 
            break;
            default: printf("severite non renseignee"); 
            break;
        }
        printf("\n");
        vic=vic->suivant;
        num++;
    }
}

void afficherAccident(pArbre pliste, long long accident_id) { // Affiche le récapitulatif d'un accident
    if(pliste==NULL){
        printf("Pas d'accident enregistre.\n");
        return;
    }
    pArbre p1=rechercherAccident(pliste, accident_id);
    if(p1==NULL) {
        printf("Aucun accident ne correspond a la recherche.\n");
        return;
    }
    printf("\nRecapitulatif de l'accident recherché:\n");
    Vehicule* v=p1->liste_vehicule;
    int i=1;
    while(v!=NULL) {
        printf("\nVehicule %d (ID : %d) - Trajet : ", i, v->vehicule_id);
        switch(v->type_trajet){
            case -1:
            case 0: printf("non renseigne"); 
            break;
            case 1: printf("domicile -> travail"); 
            break;
            case 2: printf("domicile -> ecole");
            break;
            case 3: printf("courses"); 
            break;
            case 4: printf("deplacement professionnel"); 
            break;
            case 5: printf("loisirs"); 
            break;
            default: printf("autres"); 
            break;
        }
        printf("\n");
        afficherVictime(v);
        i++;
        v=v->suivant;
    }
    printf("\n");
}

void menu(pArbre pliste){
	int x,y, choix; 
	do{
    	 // Saisie de l'année
    	do{
        printf("Saisissez l'annee que vous voulez consulter de 2005 à 2024 : ");
        scanf("%d", &a);
        viderBuffer(); // Nettoie le buffer après le scanf
        if((scanf("%d", &a))!=1 || a<2005 || a>2024) {
            printf("Saisie invalide. Veuillez entrer une annee entre 2005 et 2024.\n");
        }
        }while((scanf("%d", &a))!=1 || a<2005 || a>2024);
        viderBuffer(); 
        // Saisie du collision_id
    	do{
    	printf(" Indiquer le collision id de l'accident que vous voulez consulter: \n"); 
    	scanf("%d", &y); 
    	if ((scanf("%d", &y))!=1 || y<0) {
            printf("Saisie invalide. Veuillez entrer une annee entre 2005 et 2024.\n");
        }
    	}while((scanf("%d", &y))!=1 || y<0);
    	
    	// Calcul clé et affichage
    	long long accident_id=(long long)x*100000000+(long long)y; 
	    afficherAccident(pliste, accident_id); 
	    
	    // Demander s'il veut continuer ou quitter
        do{
            printf("Voulez-vous rechercher un autre accident ? (1 : Oui / 0 : Quitter) : ");
            retour_scanf=scanf("%d", &choix);
            viderBuffer();

            if(retour_scanf!=1 || (choix!=0 && choix!=1)) {
                printf("Choix invalide. Tapez 1 pour continuer ou 0 pour quitter.\n");
            }
        } while(retour_scanf!=1 || (choix!=0 && choix!=1));
	}while(choix != 0);
}

void libererVictime(Victime* vic){
	Victime *tmp=NULL; 
	while(vic!=NULL){
		tmp=vic; 
		vic=vic->suivant; 
		free(tmp); 
	}
}

void libererVehicule(Vehicule* v) {
    Vehicule* tmp=NULL;
    while (v!=NULL) {
        tmp=v;
        v=v->suivant;
        libererVictime(tmp->liste_victime); // Libère d'abord les victimes de ce véhicule
        free(tmp);
    }
}

void libererAvl(pArbre pliste) {
    if (pliste==NULL) {
        return;
    }
    libererAvl(pliste->fg);
    libererAvl(pliste->fd);
    libererVehicule(pliste->liste_vehicule); // Libère d'abord les véhicules de cet accident
    free(pliste);
}

void mode_crash_data(char* nom_fichier){
	pArbre pliste=NULL; // Initialisation d'un AVL vide
	FILE* fi=fopen("nom_fichier", "r"); // faire ca dans les autres modes 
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
while(fscanf(fi, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &a, &b, &c, &d, &e, &f, &g, &h, &i) == 9) {
        long long accident_id = (long long)a * 100000000LL + (long long)b;
        pliste=insertAVL_rec(pliste, accident_id, &j);
        pArbre accident=rechercherAccident(pliste, accident_id);
        if(accident!=NULL) {
            Vehicule* v=AjouterVehicule(accident, c, i);
            int age;
            int calcul_age=a-h;
            if(h>0 && calcul_age>=0 && calcul_age<=130) {
                age=calcul_age;
            } 
            else{
                age=-1; // Age non renseigné ou incoherent
            }
            ajouterVictime(v, age, e, f, g);
        }
    }
    fclose(fi);

    // Menu
    menu(pliste);

    // Libération complète de la mémoire (arbre + véhicules + victimes)
    libererAvl(pliste);
    return 0;
}


