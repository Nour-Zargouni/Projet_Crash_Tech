// buffer avant chque scanf
// si pas de victimes afficher juste 0
// faire une boucle pour redemander a l'utilisateur (il quitte quand il appuiesur 0)
// verifier qu'on a pas ecrit n'importe quoi pour les != argv
// faire un .h pour les bibli et on enleve les bibli de tt les autres .h 
// rajt securité pour le fichier 
// faire en sorte que quand on ecrit n'importe quoi quand on execute ca fasse pas une erreur de segmentation (saisissez l'année que vous voulez consulter: ukjh g i Erreur de segmentation) 

#include"biblio.h"
#include"crash_data.h"

// errreur en rouge 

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


void afficherVictime(Vehicule* v) {
    if(v==NULL){
        return;
    }
    Victime* vic=v->liste_victime;
    int num=1;

    // Compter le nombre de victimes
    int total=0;
    Victime* p=vic;
    while(p!=NULL) {
        total++;
        p=p->suivant;
    }
    // Affiche le nombre total 
    printf("\n\033[1;32m");
    printf("  👥 VICTIMES TOTALES: %d\n", total);
    printf("\033[0m");
    
    // si il n'y a aucune victime
    if(vic==NULL) {
        printf("\033[1;37m");
        printf("  Aucune victime enregistrée \n");
        printf("\033[0m");
        return;
    }

    // affichage de toutes les victimes
    while(vic!=NULL) {
        printf("\033[1;36m");
        printf("\n  👤 VICTIME %d\n", num);
        printf("\033[0m");

        // Age
        printf("  Age : ");
        if(vic->age>0 || vic->age<130) {
            printf("%d ans\n", vic->age);
        }
        else {
            printf("Non renseigné\n");
        }

        // Genre
        printf("  Genre : ");
        switch(vic->genre) {
            case 1:
                printf("\033[1;34mHomme\033[0m\n");
                break;
            case 2:
                printf("\033[1;35mFemme\033[0m\n");
                break;
            default:
                printf("Non renseigné\n");
                break;
        }

        // Severite
        printf("  Severité : ");
        switch(vic->severite){
            case 1:
                printf("\033[1;32mIndemne\033[0m\n");
                break;
            case 2:
                printf("\033[1;31mDécedé\033[0m\n");
                break;
            case 3:
                printf("\033[1;31mBlessé grave\033[0m\n");
                break;
            case 4:
                printf("\033[1;33mBlessé léger\033[0m\n");
                break;
            default:
                printf("Non renseignée\n");
                break;
        }

        printf("  ----------------------------------------\n");

        vic=vic->suivant;
        num++;
    }
}

void afficherAccident(pArbre pliste, long long accident_id) {
    if(pliste==NULL) {
        printf("\033[1;31m");
        printf("\n🚨 Aucun accident enregistré\n");
        printf("\033[0m");
        return;
    }
    pArbre p1 = rechercherAccident(pliste, accident_id);
    if(p1 == NULL) {
        printf("\033[1;31m");
        printf("\n🚨 Aucun accident ne correspond à la recherche\n");
        printf("\033[0m");
        return;
    }

    printf("\033[1;36m");
    printf("\n==================================================\n");
    printf("               🚗 ROAD DATA 🚗\n");
    printf("             🚨 ACCIDENT TROUVE\n");
    printf("==================================================\n");
    printf("\033[0m");

    printf("\033[1;33m");
    printf("\n  🆔 Accident_id : %lld\n", p1->accident_id);
    printf("\033[0m");

    printf("\033[1;36m");
    printf("\n--------------------------------------------------\n");
    printf("\033[0m");

    Vehicule* v = p1->liste_vehicule;
    int i=1;

    while(v!=NULL){
        printf("\033[1;33m");
        printf("\n  🚘 VEHICULE %d\n", i);
        printf("  ========================================\n");
        printf("\033[0m");

        printf("  Vehicule_id : %d\n", v->vehicule_id);

        printf("\033[1;35m");
        printf("  📍 Type de trajet : ");
        printf("\033[0m");

        switch(v->type_trajet){
            case -1:
            case 0:
                printf("Non renseigné\n");
                break;
            case 1:
                printf("Domicile -> travail\n");
                break; 
            case 2:
                printf("Domicile -> école\n");
                break;
            case 3:
                printf("Courses\n");
                break;

            case 4:
                printf("Déplacement professionnel\n");
                break;
            case 5:
                printf("Loisirs\n");
                break;
            default:
                printf("Autres\n");
                break;
        }

        // Affichage des victimes du vehicule
        afficherVictime(v);
        v = v->suivant;
        i++;
    }

    printf("\033[1;36m");
    printf("\n==================================================\n");
    printf("              FIN DU RECAPITULATIF\n");
    printf("==================================================\n");
    printf("\033[0m");
}


/*void menu2(pArbre pliste){
	int x,y,choix;
	do{
		int recup;
		// Saisie de l'annee
		do{
			printf("Saisissez l'annee que vous voulez consulter de 2005 a 2024 : \n");
			recup=scanf("%d",&x);
			viderBuffer();
			if(recup!=1 || x<2005 || x>2024){
				printf("Saisie invalide. Veuillez entrer une annee entre 2005 et 2024.\n");
			}
		}while(recup!=1 || x<2005 || x>2024);

		// Saisie du collision_id
		do{
			printf("Indiquer le collision id de l'accident que vous voulez consulter : \n");
			recup=scanf("%d",&y);
			viderBuffer();
			if(recup!=1 || y<0){
				printf("Saisie invalide. Veuillez entrer un identifiant positif ou nul.\n");
			}
		}while(recup!=1 || y<0);

		// Calcul cle et affichage
		long long accident_id=(long long)x*100000000LL+(long long)y;
		afficherAccident(pliste,accident_id);

		// Demander s'il veut continuer ou quitter
		do{
			printf("Voulez-vous rechercher un autre accident ? (1 : Oui / 0 : Quitter) : \n");
			recup=scanf("%d",&choix);
			viderBuffer();
			if(recup!=1 || (choix!=0 && choix!=1)){
				printf("Choix invalide. Tapez 1 pour continuer ou 0 pour quitter.\n");
			}
		}while(recup!=1 || (choix!=0 && choix!=1));
	}while(choix!=0);
	printf("fin du programme\n"); 
}*/

void menu2(pArbre pliste){
    int x, y, choix;
    int recup;

    do {
        printf("\033[1;36m");
        printf("\n==================================================\n");
        printf("                MENU DE RECHERCHE \n");
        printf("==================================================\n");
        printf("\033[0m");

        // 1. Saisie de l'année
        do {
            printf("\n  📅 Saisissez l'annee (2005 - 2024) : \n");
            printf("-> ");
            
            recup = scanf("%d", &x);
            viderBuffer();
            
            if(recup != 1 || x < 2005 || x > 2024){
                printf("\033[1;31m");
                printf("  [!] Saisie invalide. Veuillez entrer une annee entre 2005 et 2024.\n");
                printf("\033[0m");
            }
        } while(recup != 1 || x < 2005 || x > 2024);

        // 2. Saisie du collision_id
        do {
            printf("\n  🆔 Indiquez le collision ID de l'accident : \n");
            printf("-> ");
            
            recup = scanf("%d", &y);
            viderBuffer();
            
            if(recup != 1 || y < 0){
                printf("\033[1;31m");
                printf("  [!] Saisie invalide. Veuillez entrer un identifiant positif ou nul.\n");
                printf("\033[0m");
            }
        } while(recup != 1 || y < 0);

        // Calcul clé et affichage
        long long accident_id = (long long)x * 100000000LL + (long long)y;
        
        afficherAccident(pliste, accident_id);

        // 3. Demander s'il veut continuer ou quitter
        printf("\033[1;36m");
        printf("\n--------------------------------------------------\n");
        printf("\033[0m");
        
        do {
            printf("\033[1;33m");
            printf("  Voulez-vous rechercher un autre accident ?\n");
            printf("\033[0m");
            printf("  (1 : Oui / 0 : Quitter) : \n  > ");
            
            recup = scanf("%d", &choix);
            viderBuffer();
            
            if(recup != 1 || (choix != 0 && choix != 1)){
                printf("\033[1;31m");
                printf("  [!] Choix invalide. Tapez 1 pour continuer ou 0 pour quitter.\n");
                printf("\033[0m");
            }
        } while(recup != 1 || (choix != 0 && choix != 1));

    } while(choix != 0);

    // Sortie propre avec la même DA
    printf("\033[1;36m");
    printf("\n==================================================\n");
    printf("                FIN DU PROGRAMME\n");
    printf("==================================================\n");
    printf("\033[0m");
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

void affichageAccueil3(){
    printf("\033[1;36m");
    printf("\n==================================================\n");
    printf("                  🚗 ROAD DATA 🚗\n");
    printf("==================================================\n");
    printf("\033[0m");

    printf("\033[1;31m");
    printf("\n                  🚨 CRASH DATA\n");
    printf("\033[0m");

    printf("\033[1;33m");
    printf("\n          📊 ANALYSE DES ACCIDENTS ROUTIERS\n");
    printf("\033[0m");

    printf("\033[1;32m");
    printf("\n          🚘 VEHICULES - 👥 VICTIMES - 📍 TRAJETS\n");
    printf("\033[0m");

    printf("\033[1;36m");
    printf("\n==================================================\n");
    printf("\033[0m");

    printf("\n             BIENVENUE DANS CRASH DATA !\n");
    printf("\033[1;36m");
    printf("\n==================================================\n");
    printf("\033[0m");
}

void lancerCrashData(const char* nom_fichier){
	if(nom_fichier==NULL || nom_fichier[0]=='\0'){
		printf("Erreur : nom de fichier invalide\n");
		exit(1);
	}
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
while(fscanf(fi, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &a, &b, &c, &d, &e, &f, &g, &h, &i) == 9) {
        long long accident_id = (long long)a * 100000000LL + (long long)b;
        pliste=insertAVL_rec(pliste, accident_id, &j);
        pArbre accident=rechercherAccident(pliste, accident_id);
        if(accident!=NULL){
			Vehicule* v=AjouterVehicule(accident, c, i);
			if(v!=NULL){
				int age;
				int calcul_age=a-h;
				if(h>0 && calcul_age>=0 && calcul_age<=130){
					age=calcul_age;
				}else{
					age=-1;
				}
				ajouterVictime(v, age, e, f, g);
			}
		}
    }
    fclose(fi);
    // affichage de l'accueil 
    affichageAccueil3(); 
    // Menu
    menu2(pliste);

    // Libération complète de la mémoire (arbre + véhicules + victimes)
    libererAvl(pliste);
    return;
}

    
