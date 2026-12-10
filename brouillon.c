// faire un buffer
int main(int argc, char ** argv){
	if(strcmp(argv[1],"YEAR_DATA")==0){
		mode_crash_data(argv[2]);
	}

}

// buffer avant chque scanf
// si pas de victimes afficher juste 0
// faire une boucle pour redemander a l'utilisateur (il quitte quand il appuiesur 0)
// verifier qu'on a pas ecrit n'importe quoi pour les != argv
// faire un .h pour les bibli et on enleve les bibli de tt les autres .h 
// rajt securité pour le fichier 
// faire en sorte que quand on ecrit n'importe quoi quand on execute ca fasse pas une erreur de segmentation (saisissez l'année que vous voulez consulter: ukjh g i Erreur de segmentation) 


#include<stdio.h>
#include<stdlib.h>

void buffer(){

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

Vehicule* AjouterVehicule(pArbre pliste, int vehicule_id, int type_trajet) { // Recherche un véhicule par son identifiant dans l'accident ; s'il existe déjà, le renvoie sans doublon, sinon le crée et l'insère en tête de la liste des véhicules de l'accident.
    pArbre p1=pliste; 
    while(p1->liste_vehicule!=NULL){
        if(p1->liste_vehicule->vehicule_id==vehicule_id){
            return p1->liste_vehicule; // Le véhicule existe déjà dans cet accident
        }
        p1->liste_vehicule=p1->liste->vehicule->suivant;
    }
    // Le véhicule n'était pas encore dans la liste: on le crée et on l'insère en tête
    Vehicule* nouveau=creationVehicule(vehicule_id, type_trajet);
    nouveau->suivant=p1->liste_vehicule;
    p1->liste_vehicule=nouveau;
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


/*void mode_crash_data(char* nom_fichier){
pArbre pliste=NULL; // Initialisation d'un AVL vide
	FILE* fi=fopen(nom_fichier, "r"); // faire ca dans les autres modes 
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
		 long long accident_id = (long long)a*100000000+(long long)b; // Clé unique combinant l'année et le collision_id
		 pliste=insertAVL_rec(pliste, accident_id, &j);
		 pArbre accident=rechercherAccident(pliste, accident_id); //récupération du noeud
		 if (accident!=NULL) {
			Vehicule* v=AjouterVehicule(accident, c, i);
		}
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

}*/


void afficherVictime(Vehicule* v, int i){
	printf(" Victime numéro %d: \n", i); 
	if(v->liste_victime->age!=-1){
		printf(" Age: %d, ", v->liste_victime->age); 
	}
	else{
		printf(" Age incohérent ou absent, "); 
	}
	printf(" Genre:  "); 
		switch case(v->liste_victime->genre){
			case 1: printf("Homme, ");
			break;
			case 2: printf("Femme, ");
			break;
			default : printf("non renseigné \n");
		}
	printf("Severité de la blessure:  "); 
		switch case(v->liste_victime->severite){
			case 1: printf("Indemne, ");
			break;
			case 2: printf("Tué, ");
			break;
			case 3: printf("Blessé grave, ");
			break;
			case 4: printf("Blessé léger, ");
			break;
			default : printf("non renseigné \n");
		}
}

void afficherAccident(pArbre pliste, long long accident_id){
	if(pliste==NULL){
		printf(" Pas d'accident enregistré\n"); 
	}
	printf(" Récapitulatif de l'accident recherché\n"); 
	pArbre p1=pliste; 
	while(p1!=NULL){
		if(accident_id<p1->accident_id){
			p1=p1->fg; 
		}    
		else if(accident_id>p1->accident_id){
			p1=p1->fd; 
		}
		else{
			printf(" Voici la liste de véhicule: \n"); 
			Vehicule* v=p1->liste_vehicule; 
			int i=1; 
			while(v!=NULL){
				printf(" Véhicule %d: véhicule_id: %d  type de trajet:", i, p1->liste_vehicule->vehicule_id);
				switch case(p1->liste_vehicule->type){
					case -1 :
					case 0:  printf("non renseigné \n");
					break;
					case 1: printf("Domicile -> travail \n");
					break;
					case 2: printf("Domicile -> Ecole \n");
					break;
					case 3: printf("Courses \n");
					break;
					case 4: printf("Déplacement professionel \n");
					break;
					case 5: printf("Loisirs \n");
					break;
					default : printf(" autres  \n");
					}
					printf(" Voici la liste de victimes associé à ce véhicule: \n); 
					afficherVictime(v, i); 
					i++; 
				}
		}
			return; 
			p1=p1->suivant; 
	}
	printf(" Aucun accident ne correspond à la recherche \n
}

void menu(pArbre pliste){
	int x,y; 
	do{
	printf(" Indiquer l'année de l'accident que vous voulez consulter: \n); 
	scanf("%d", &x); 
	}while(x<2005 || x>2024); 
	do{
	printf(" Indiquer le collision id de l'accident que vous voulez consulter: \n); 
	scanf("%d", &y); 
	}while(y<0); 
	long long accident_id=(long long)x*100000000+(long long)y; 
	afficherAccident(pliste, accident_id); 
}

void libererVictime(Victime* vic){
	Victime *tmp=NULL; 
	while(vic!=NULL){
		tmp=vic; 
		vic=vic->suivant; 
		free(tmp); 
	}
}

void libererVehicule(Vehicule* v){
	Vehicule *tmp=NULL; 
	while(v!=NULL){
		tmp=v; 
		v=v->suivant; 
		free(tmp); 
	}
}

void libererAvl(pArbre pliste){
	pArbre tmp=NULL; 
	while(pliste!=NULL){
		tmp=pliste; 
		pliste=pliste->suivant; 
		free(tmp); 
	}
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
		 long long accident_id=(long long)a*100000000+(long long)b; // Clé unique combinant l'année et le collision_id
		 pliste=insertAVL_rec(pliste, accident_id, &j);
		 pArbre accident=rechercherAccident(pliste, accident_id); //récupération du noeud
		 if (accident!=NULL) {
			Vehicule* v=AjouterVehicule(accident, c, i);
		}
		    int age;
            int calcul_age=a-h;
            if (h>0 && a-h>=0 && calcul_age<=130) {
                age=a-h;
            }
            else{
                age=-1; // Age non renseigné ou incoherent
            }
			Victime* vic=ajouterVictime(v, age, e, f, g);
		}
	}
	fclose(fi); 
	// menu 
	menu(pliste); 
	//liberation memoire
	libererVictime(vic); 
	libererVehicule(v); 



void afficherAccueil() {

    printf("\033[1;36m");
    printf("\n");
    printf("  ==================================================\n");
    printf("                                                    \n");
    printf("              🚗  ROAD DATA  🚗                    \n");
    printf("                                                    \n");
    printf("  ==================================================\n");
    printf("\033[0m");

    printf("\033[1;35m");
    printf("\n          📊 STATISTIQUES DE SECURITE ROUTIERE\n");
    printf("\033[0m");

    printf("\033[1;33m");
    printf("\n          🚦 Analyse des accidents de la route\n");
    printf("\033[0m");

    printf("\033[1;32m");
    printf("\n          📅 Donnees disponibles : 2005 - 2024\n");
    printf("\033[0m");

    printf("\033[1;34m");
    printf("\n  ==================================================\n");
    printf("\033[0m");

    printf("\033[1;37m");
    printf("\n          👋 BIENVENUE SUR NOTRE PROGRAMME !\n");
    printf("\n          🚘 Consultez les statistiques routieres\n");
    printf("\033[0m");

    printf("\033[1;36m");
    printf("\n  ==================================================\n\n");
    printf("\033[0m");
}

void afficherBilan(Annee tab[], int indice, int x) {

    printf("\n");

    // Titre du bilan
    printf("\033[1;36m");
    printf("==================================================\n");
    printf("              🚗 ROAD DATA 🚗\n");
    printf("==================================================\n");
    printf("\033[0m");

    printf("\033[1;35m");
    printf("\n              📊 BILAN DE L'ANNEE %d\n", x);
    printf("\033[0m");

    printf("\033[1;36m");
    printf("\n--------------------------------------------------\n");
    printf("\033[0m");

    // Nombre total d'accidents
    printf("\033[1;37m");
    printf("\n  🚘 NOMBRE TOTAL D'ACCIDENTS : %d\n",
           tab[indice].nb_total_accident);
    printf("\033[0m");

    printf("\033[1;36m");
    printf("\n--------------------------------------------------\n");
    printf("\033[0m");

    // Victimes indemnes
    printf("\033[1;32m");
    printf("\n  🟢 Victimes indemnes : %d\n",
           tab[indice].indemne);
    printf("\033[0m");

    // Victimes décédées
    printf("\033[1;31m");
    printf("\n  🔴 Victimes decedees : %d\n",
           tab[indice].mort);
    printf("\033[0m");

    // Blessés graves
    printf("\033[1;33m");
    printf("\n  🟠 Blesses graves : %d\n",
           tab[indice].blesse_grave);
    printf("\033[0m");

    // Blessés légers
    printf("\033[1;35m");
    printf("\n  🟣 Blesses legers : %d\n",
           tab[indice].blesse_leger);
    printf("\033[0m");

    printf("\033[1;36m");
    printf("\n==================================================\n");
    printf("                 FIN DU BILAN\n");
    printf("==================================================\n");
    printf("\033[0m");

}


void afficherErreur(const char* message) {

    printf("\033[1;31m"); // Rouge

    printf("\n");
    printf("        ⚠️  ERREUR  ⚠️ \n");
    printf("   --------------------------------\n");
    printf("       %s\n", message);
    printf("   --------------------------------\n");

    printf("\033[0m"); // Retour couleur normale
}



	libererAvl(pliste); 
	return 0; 
}

