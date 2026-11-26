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
}Chainon; 

typedef struct{
	int debut; 
	int fin; 
}Tranche; 

Chainon* creationChainon(int age){ // fonction qui permet de créer un chainon contenant un tableau où chaque case correspond à un genre
    Chainon* nouveau=malloc(sizeof(Chainon)); 
    if(nouveau==NULL){
        exit(5); 
    }
    nouveau->age=age; 
    for(int i = 0; i < 3; i++) { // initialise toutes les cases à zéro 
        nouveau->stats_par_genre[i].conducteur=0;
        nouveau->stats_par_genre[i].passager=0;
        nouveau->stats_par_genre[i].pieton=0;
    }
    nouveau->suivant=NULL; 
    return nouveau; 
}

int existeAge(Chainon* pliste, int age){ // va permettre de renseigner à l'utilisateur si l'âge qu'il cherche existe ou non 
    if(pliste==NULL){
        return 0; 
    }
    Chainon* p1=pliste; 
    while(p1!=NULL){
        if(p1->age==age){
            return 1;
        }
        p1=p1->suivant;
    }
    return 0; 
}

void incrementerStats(StatsUsagers stats[], int type_usager, int genre){ // procédure permettant d'incrémenter les types d'usagers en fonction de leur genre
   if (type_usager==1) {
        stats[genre].conducteur++;
    }   
    else if (type_usager==2) {
        stats[genre].passager++;
       }
    else if (type_usager==3) {
        stats[genre].pieton++;
       }
}

Chainon* insertCroissant(Chainon* pliste, int age, int genre, int type_usager){ // permet d'insérer chaque chaînon correspondant à un age dans l'ordre croisant pour facilité l'affichage de la pyramide des âges
   // liste vide ou âge plus petit que la tête de liste
    if(pliste==NULL || age<pliste->age){
        Chainon* nouveau = creationChainon(age);
        incrementerStats(nouveau->stats_par_genre, type_usager, genre);
       
        nouveau->suivant = pliste;
        return nouveau; // Devient la nouvelle tête
    }

    // si l'âge existe déjà en tête de liste
    if (pliste->age==age) {
        incrementerStats(pliste->stats_par_genre, type_usager, genre);
        return pliste;
    }

    // on parcours de la liste pour trouver la bonne position
    Chainon* p1=pliste; 
    while (p1->suivant != NULL && p1->suivant->age < age) {
        p1=p1->suivant; 
    }

    // on regarde si l'âge existe déjà sur le chaînon suivant
    if (p1->suivant!=NULL && p1->suivant->age==age) {
        incrementerStats(p1->suivant->stats_par_genre, type_usager, genre);
        return pliste;
    }
	// s'il n'existe pas, on crée le nouveau chaînon et on l'insère après p1
    Chainon* nouveau = creationChainon(age);
    incrementerStats(nouveau->stats_par_genre, type_usager, genre);
    
    nouveau->suivant = p1->suivant;
    p1->suivant = nouveau;

    return pliste;
}

void afficherPyramideIntersection(Chainon* pliste, int choix, int filtre_genre, int filtre_type, Tranche intervalle) {
    // choix: par genre=1, par type d'usager=2, par type précis=3, par genre précis=4, intersection entre genre et type précis=5
    // filtre_genre: pas de filtre=-1, homme=1, femme=2, non révélé=0
    //filtre_type: pas de filtre=-1, conducteur=1, passager=2, piéton=3
    // intervalle d'âge pour lequel on va consulter les données pour chaque âge 
    
    // Condition d'arrêt
    if (pliste == NULL) {
        return;
    }

    // Appel récursif (du plus vieux au plus jeune)
    afficherPyramideIntersection(pliste->suivant, choix, filtre_genre, filtre_type, intervalle);
	
    
    // 1er cas: stats par âge par genres (tous types confondus)
    if(choix==1){
        for(int i=0; i<3; i++){
        	if(pliste->age>intervalle.debut && pliste->age<intervalle.fin){
        		int total=pliste->stats_par_genre[i].conducteur+pliste->stats_par_genre[i].passager+pliste->stats_par_genre[i].pieton;
            		printf(" Genre %d : %d impliqués\n", i, total);
            	}
        }
    }
    // 2e cas: stats par âge par type d'usager (tous genres confondus)
    else if(choix==2){
    	 int total_conducteur=0;
    	 int total_passager=0; 
    	 int total_pieton=0; 
        for(int i=0; i<3; i++) { 
        	if(pliste->age>intervalle.debut && pliste->age<intervalle.fin){
			total_conducteur+=pliste->stats_par_genre[i].conducteur;
			total_passager+=pliste->stats_par_genre[i].passager;
			total_pieton+=pliste->stats_par_genre[i].pieton;
		}
	}
            printf("  -> conducteur: %d impliqués\n", total_conducteur);
            printf("  -> passager : %d impliqués\n", total_passager);
            printf("  -> piéton : %d impliqués\n", total_pieton);
        }
 
    // 3e cas: un type précis pour tous les genres
    else if(choix==3){
        int total_type=0;
        for(int i=0; i<3; i++) {
            if(pliste->age>intervalle.debut && pliste->age<intervalle.fin){
		    if(filtre_type==1){ 
					total_type+=pliste->stats_par_genre[i].conducteur;
				}
		    else if(filtre_type==2){ 
					total_type+=pliste->stats_par_genre[i].passager;
		    }
		    else if(filtre_type==3){ 
					total_type+=pliste->stats_par_genre[i].pieton;
	    	    }
	    }
        }
        printf("  -> Type %d (tous genres) : %d impliqués\n", filtre_type, total_type);
        
    }
    
    // 4e cas: un genre précis pour tous les types
    else if(choix==4){
    	int total_homme=0; 
    	int total_femme=0; 
    	int total_non_révélé=0; 
    	if(pliste->age>intervalle.debut && pliste->age<intervalle.fin){
	    	if(filtre_genre==1){
			total_homme=pliste->stats_par_genre[filtre_genre].conducteur+pliste->stats_par_genre[filtre_genre].passager+pliste->stats_par_genre[filtre_genre].pieton;
			printf("  -> Hommes (tous types) : %d impliqués\n", total_homme);
	    	}
	    	if(filtre_genre==2){
			total_femme=pliste->stats_par_genre[filtre_genre].conducteur+pliste->stats_par_genre[filtre_genre].passager+pliste->stats_par_genre[filtre_genre].pieton;
			printf("  -> Femmes (tous types) : %d impliqués\n", total_femme);
	    	}
	    	if(filtre_genre==0){
			total_non_révélé=pliste->stats_par_genre[filtre_genre].conducteur+pliste->stats_par_genre[filtre_genre].passager+pliste->stats_par_genre[filtre_genre].pieton;
			printf("  -> Non révélés (tous types) : %d impliqués\n", total_non_révélé);
	    	}
	}
    }
    
    // 5e cas : intersectionnalité (genre+type précis)
    else if(choix==5){
        int valeur=0;
        if(pliste->age>intervalle.debut && pliste->age<intervalle.fin){
		if (filtre_type==1){ 
				valeur=pliste->stats_par_genre[filtre_genre].conducteur;
			}
		else if(filtre_type==2){ 
				valeur=pliste->stats_par_genre[filtre_genre].passager;
			}
		else{
				valeur=pliste->stats_par_genre[filtre_genre].pieton;
			}
	}
        printf("  -> Filtre croisé (Genre %d, Type %d) : %d impliqués\n", filtre_genre, filtre_type, valeur);
    }
}

void menu(Chainon* pliste, int* choix, int* filtre_genre, int* filtre_type, Tranche* intervalle){ // pn utilise des pointeurs afin de récupérer les valeurs renseigné pour les utiliser dans affichePyramide
	if(choix==NULL || filtre_genre==NULL || filtre_type==NULL){ // verification des pointeurs
        return;
    }
    // Affiche les choix possibles.
	printf("\n===== MENU PYRAMIDE DES AGES =====\n");
	printf("1 - Statistiques par genre\n");
	printf("2 - Statistiques par type d'usager\n");
	printf("3 - Un type d'usager precis\n");
	printf("4 - Un genre precis\n");
	printf("5 - Intersection genre et type\n");
	printf("Votre choix : ");
    // est ce qu'iol faut verifier le cas où l'utilisateur saisie un caractère 
	scanf("%d", choix); // Récupère la saisie de l'utilisateur
	if(*choix<0 || *choix>5){  // Vérifie que la saisie est valide.
		printf(" Errreur, choix invalide\n"); 
		menu(pliste, choix, filtre_genre, filtre_type, intervalle); 
	}
	
	// choix de la tranche d'age
	
	printf("Saisissez le début de la tranche d'âge que vous souhaitez consulter: \n"); 
	scanf("%d", &(intervalle->debut)); 
	printf("Saisissez la fin de la tranche d'âge que vous souhaitez consulter: \n"); 
	scanf("%d", &(intervalle->fin) ); 
	if(intervalle->debut<0 || intervalle->fin>120){
		printf("intervalle invalide! \n"); 
		menu(pliste, choix, filtre_genre, filtre_type, intervalle); 
	} 
	
	// Demande les filtres nécessaires selon le choix.
    if(*choix==3 || *choix==4 || *choix==5) {
		if(*choix==3){
			do{
			printf("1 - Conducteur \n"); 
			printf("2 - Passager \n"); 
			printf("3 - Piéton \n"); 
			printf(" Saisissez le type d'usager que vous voulez consulter: \n");
			scanf("%d", filtre_type); 
			}while(*filtre_type==0 || *filtre_type<-1 || *filtre_type>3); 
		}
		else if(*choix==4){
			do{
				printf("1 - Homme \n"); 
				printf("2 - Femme \n"); 
				printf("0 - Non révélé \n"); 
				printf(" Saisissez le genre que vous voulez consulter: \n");
				scanf("%d", filtre_genre); 
			}while(*filtre_genre<-1 || *filtre_genre>2); 
		}
    		else{
			printf("1 - Conducteur \n"); 
			printf("2 - Passager \n"); 
			printf("3 - Piéton \n"); 
			printf(" Saisissez le type d'usager que vous voulez consulter: \n");
			scanf("%d", filtre_type); 
			printf("1 - Homme \n"); 
			printf("2 - Femme \n"); 
			printf("3 - Non révélé \n"); 
			printf(" Saisissez le genre que vous voulez consulter: \n");
			scanf("%d", filtre_genre); 
		}
			
	}
	printf(" \n"); 
}

void libererListe(Chainon* pliste) { // procédure permettant de libérer la mémoire alloué
    Chainon* p1=pliste;
    while(p1!=NULL) {
        Chainon* tmp=p1;
        p1=p1->suivant;
        free(tmp); // On libère le chaînon actuel
    }
}


void afficheListe(Chainon *pliste){
	while(pliste!=NULL){
	printf("\n age :%d  conducteur homme : %d \n", pliste->age, pliste->stats_par_genre[1].conducteur);
	pliste=pliste->suivant;
	}

}
int main(int argc, char** argv){
	/*if(argc!=3){
		printf("erreur dans le nombre d'argument"); 
		exit(1); 
	}*/
    Chainon* pliste=NULL;
	FILE* fi=fopen("test2,csv.csv", "r"); 
	if(fi==NULL){
		printf("erreur ouverture fichier");
		exit(2); 
	}
	int a,b,c,d,e,f,g,h,i; 
	char temp[1000]; 
	fgets(temp, 999, fi);
	while(fscanf(fi, "%d;%d;%d;%d;%d;%d;%d;%d;%d",&a,&b,&c,&d,&e,&f,&g,&h,&i)==9){
		int age=a-h;      
		int genre=g;     
		int type_usager=e;
		pliste=insertCroissant(pliste, age, genre, type_usager);
	}
	fclose(fi); 

	//menu avc les filtres 
	int choix, filtre_genre, filtre_type;
	Tranche intervalle; 
	//initialisation par défaut
	intervalle.debut=0; 
	intervalle.fin=0; 
	filtre_type=-1; 
	filtre_genre=-1, 
	choix=0; 
	// menu 
	menu(pliste, &choix, &filtre_genre, &filtre_type, &intervalle); 
	// affichage
	printf("=== PYRAMIDE DES AGES ===\n");
	printf(" Tranche d'âge: %d à %d ans\n", intervalle.debut, intervalle.fin);
	afficherPyramideIntersection(pliste, choix, filtre_genre, filtre_type,  intervalle); 
	// liberation de la mémoire 
	libererListe(pliste); 

    return 0; 
}











