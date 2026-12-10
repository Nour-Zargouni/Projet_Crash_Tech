#include"biblio.h"
#include"age_data.h"

// changer les genre chiffre et type chiffre 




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


void incrementerStats(StatsUsagers stats[], int type_usager, int genre){ // procédure permettant d'incrémenter les types d'usagers en fonction de leur genre
	if (stats==NULL || genre<0 || genre>2){
    return;
    }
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

int calculerTotalTranche(Compteurs* compteurs){// fonction qui calcule le nombre total d'impliqués dans un tranche d'âge 
	int total=0;
	for(int i=0; i<3; i++){
		total+=compteurs->stats_par_genre[i].conducteur+compteurs->stats_par_genre[i].passager+compteurs->stats_par_genre[i].pieton; 
	}
	return total;
}

void afficherBarre(float pourcentage, const char* nom, const char* couleur) {
    int longueur = (int)(pourcentage / 5);

    printf("%s  %-15s | ", couleur, nom);

    for(int i = 0; i < longueur; i++) {
        printf("#");
    }

    printf(RESET " %.2f %%\n", pourcentage);
}


void afficherStatsTranche(Compteurs* compteurs, int choix, int filtre_genre, int filtre_type, int intervalle){ // affiche les statistiques cumulées d'une tranche d'âge
	
	printf("\033[1;36m");
	printf("\n  Tranche d'age : %d - %d ans\n", compteurs->tranche_actuelle, compteurs->tranche_actuelle+intervalle-1);
	printf("  ------------------------------------------------\n");
	printf("\033[0m");
	
	int total=calculerTotalTranche(compteurs); // va nous servir comme dénominateur pour calculer les pourcentages
	// 1er cas: stats par genre 
	if(choix==1){
		for(int i=0; i<3; i++){
			int total_genre=compteurs->stats_par_genre[i].conducteur+compteurs->stats_par_genre[i].passager+compteurs->stats_par_genre[i].pieton;
			if(total>0){// pour éviter de diviser par 0
				float pourcentage=(float)total_genre/total*100; 	
				if(i==0){
           	     			afficherBarre(pourcentage, "Non reveles | ", JAUNE);
            			}
            			else if(i==1){
                			afficherBarre(pourcentage, "Hommes      | ", VERT);
          			}
            			else{
                			afficherBarre(pourcentage, "Femmes      | ", VIOLET);
            			}
			}
		}
	}
	
	// 2e cas: stats par type d'usager
	else if(choix==2){
		int total_conducteur=0; 
		int total_passager=0; 
		int total_pieton=0; 
		for(int i=0; i<3; i++){
			total_conducteur+=compteurs->stats_par_genre[i].conducteur; 
			total_passager+=compteurs->stats_par_genre[i].passager; 
			total_pieton+=compteurs->stats_par_genre[i].pieton; 
		}
		if(total>0){
			afficherBarre(((float)total_conducteur/(total)*100), "Conducteurs", VIOLET);
    			afficherBarre(((float)total_passager/(total)*100), "Passagers", VERT);
    			afficherBarre(((float)total_pieton/(total)*100), "Piétons", JAUNE);
		}
	}
	
	//3e cas: un type précis
	else if(choix==3){
		int total_type=0; 
		for(int i=0; i<3; i++){
			if(filtre_type==1){
				total_type+=compteurs->stats_par_genre[i].conducteur; 
			}
			if(filtre_type==2){
				total_type+=compteurs->stats_par_genre[i].passager; 
			}
			if(filtre_type==3){
				total_type+=compteurs->stats_par_genre[i].pieton; 
			}	
		}
		if(total>0){
			float pourcentage=(float)total_type/total*100;
			if(filtre_type==1){
				afficherBarre(pourcentage, "Conducteurs", VIOLET);
    			}
    			else if(filtre_type==2){
       				 afficherBarre(pourcentage, "Passagers", VERT);
   			}
    			else{
        			afficherBarre(pourcentage, "Piétons", JAUNE);
    			}
		}
	}
	
	// 4e cas: un genre précis
	else if(choix==4){
		int total_genre=0; 
		total_genre=compteurs->stats_par_genre[filtre_genre].conducteur+compteurs->stats_par_genre[filtre_genre].passager+compteurs->stats_par_genre[filtre_genre].pieton; 
		if(total>0){
			float pourcentage=(float)total_genre/total*100;
    			if(filtre_genre==0){
        			afficherBarre(pourcentage, "Non révélés", JAUNE);
    			}
    			else if(filtre_genre==1){
        			afficherBarre(pourcentage, "Hommes", VERT);
    			}
    			else{
        			afficherBarre(pourcentage, "Femmes", VIOLET);
    			}
		}
	}
	
	//5e cas: intersection entre genre et type d'usager précis 
	else if(choix==5){
		int valeur=0;
		if (filtre_type==1){ 
				valeur=compteurs->stats_par_genre[filtre_genre].conducteur;
		}
		else if(filtre_type==2){ 
				valeur=compteurs->stats_par_genre[filtre_genre].passager;
		}
		else{
				valeur=compteurs->stats_par_genre[filtre_genre].pieton;
		}
		if(total>0){
			 float pourcentage=(float)valeur/total*100;
			 printf("Genre %d - Type %d\n", filtre_genre, filtre_type);
    			if(filtre_genre==0){
        			afficherBarre(pourcentage, "Non révélés", JAUNE);
    			}
    			else if(filtre_genre==1){
        			afficherBarre(pourcentage, "Hommes", VERT);
    			}
    			else{
        		afficherBarre(pourcentage, "Femmes", VIOLET);
    			}
		}
	}
}

void afficherPyramideIntersection(Chainon* pliste, int choix, int filtre_genre, int filtre_type, int intervalle, Compteurs* compteurs) { //parcourt récursivement la liste chaînée, regroupe les statistiques par tranche d'âge et déclenche leur affichage.
	
	// choix: par genre=1, par type d'usager=2, par type précis=3, par genre précis=4, intersection entre genre et type précis=5
	// filtre_genre: pas de filtre=-1, homme=1, femme=2, non révélé=0
	//filtre_type: pas de filtre=-1, conducteur=1, passager=2, piéton=3
	// intervalle d'âge pour lequel on va consulter les données pour chaque âge 
    
	// Condition d'arrêt
	if (pliste==NULL){
        	return;
        }
        
	int debut=(pliste->age/intervalle)*intervalle; // Calcul du début de la tranche correspondant à l'âge du maillon actuel 
	
	// Appel récursif (du plus vieux au plus jeune)
	afficherPyramideIntersection(pliste->suivant, choix, filtre_genre, filtre_type, intervalle, compteurs);
	
	// Initialisation de la tranche actuelle lors du premier appel
	if(compteurs->tranche_actuelle==-1){
		compteurs->tranche_actuelle=debut;
	}
	 
	
	if(debut!=compteurs->tranche_actuelle){ // La tranche précédente est terminée
		afficherStatsTranche(compteurs, choix, filtre_genre, filtre_type, intervalle); // affihage des stats de la tranche précédente 	
	for(int i=0; i<3; i++) { // Réinitialisation des compteurs pour la nouvelle tranche
		compteurs->stats_par_genre[i].conducteur=0;
		compteurs->stats_par_genre[i].passager=0;
		compteurs->stats_par_genre[i].pieton=0;
	}
	compteurs->tranche_actuelle = debut;   // Mise à jour de la tranche actuelle
	}
	// Cumul des statistiques du maillon actuel dans la tranche d'âge
	for(int i=0; i<3; i++){
		compteurs->stats_par_genre[i].conducteur+=pliste->stats_par_genre[i].conducteur;
		compteurs->stats_par_genre[i].passager+=pliste->stats_par_genre[i].passager;
		compteurs->stats_par_genre[i].pieton+=pliste->stats_par_genre[i].pieton;
	}
}

void afficherAccueilAgeData(){
    printf("\033[1;36m");
    printf("\n==================================================\n");
    printf("                  🚗 ROAD DATA 🚗\n");
    printf("==================================================\n");
    printf("\033[0m");

    printf("\033[1;35m");
    printf("\n              👥 PYRAMIDE DES AGES\n");
    printf("\033[0m");

    printf("\033[1;33m");
    printf("\n          📊 Analyse des usagers de la route\n");
    printf("\033[0m");

    printf("\033[1;32m");
    printf("\n       🚘 Conducteurs - Passagers - Pietons\n");
    printf("\033[0m");

    printf("\033[1;36m");
    printf("\n==================================================\n");
    printf("\033[0m");

    printf("\n          BIENVENUE DANS AGE DATA ! \n\n");

}

void menu(int* choix, int* filtre_genre, int* filtre_type, int* intervalle){ 
    if(choix==NULL || filtre_genre==NULL || filtre_type==NULL || intervalle==NULL){ 
        return;
    }
    
    // --- MENU PRINCIPAL ---
    do{
        printf("\033[1;36m");
        printf("\n==================================================\n");
        printf("              📊 MENU PYRAMIDE DES AGES\n");
        printf("==================================================\n");
        printf("\033[0m");

        printf("  \033[1;33m[1]\033[0m Statistiques par genre\n");
        printf("  \033[1;33m[2]\033[0m Statistiques par type d'usager\n");
        printf("  \033[1;33m[3]\033[0m Un type d'usager précis\n");
        printf("  \033[1;33m[4]\033[0m Un genre précis\n");
        printf("  \033[1;33m[5]\033[0m Intersection genre et type\n");
        
        printf("\033[1;36m--------------------------------------------------\033[0m\n");
        printf("   Votre choix (1-5) : ");
        
        if(scanf("%d", choix)!=1){
            printf("\033[1;31m  [Erreur] Veuillez entrer un nombre entier.\033[0m\n");
            viderBuffer();
            *choix=-1;
        } else {
            viderBuffer();
            if(*choix<1 || *choix>5){
                printf("\033[1;31m  [Erreur] Choix invalide (veuillez choisir entre 1 et 5).\033[0m\n");
            }
        }
    }while(*choix<1 || *choix>5);

    // --- INTERVALLE D'AGE ---
    do{
        printf("\033[1;36m");
        printf("\n==================================================\n");
        printf("              ⏱️  INTERVALLE D'AGE\n");
        printf("==================================================\n");
        printf("\033[0m");
        printf("  Saisir l'intervalle d'âge souhaité (1 à 100) : ");
        
        if(scanf("%d", intervalle)!=1){
            printf("\033[1;31m  [Erreur] Veuillez entrer un nombre entier.\033[0m\n");
            viderBuffer();
            *intervalle=0;
        } else {
            viderBuffer();
            if(*intervalle<=0 || *intervalle>100){
                printf("\033[1;31m  [Erreur] Intervalle invalide (doit être entre 1 et 100).\033[0m\n");
            }
        }
    }while(*intervalle<=0 || *intervalle>100);

    // SOUS-MENUS DE FILTRES
    if(*choix==3){
        do{
            printf("\033[1;35m");
            printf("\n--------------------------------------------------\n");
            printf("              🚘 FILTRE : TYPE D'USAGER\n");
            printf("--------------------------------------------------\n");
            printf("\033[0m");
            printf("  \033[1;33m[1]\033[0m Conducteur\n");
            printf("  \033[1;33m[2]\033[0m Passager\n");
            printf("  \033[1;33m[3]\033[0m Piéton\n");
            printf("\033[1;35m--------------------------------------------------\033[0m\n");
            printf("   Saisissez votre choix : ");
            
            if (scanf("%d", filtre_type) != 1) {
                printf("\033[1;31m  [Erreur] Veuillez entrer un nombre entier.\033[0m\n");
                viderBuffer();
                *filtre_type=-1;
            } else {
                viderBuffer();
                if(*filtre_type<1 || *filtre_type>3) {
                    printf("\033[1;31m  [Erreur] Type invalide (1 à 3).\033[0m\n");
                }
            }
        }while(*filtre_type<1 || *filtre_type>3); 
    }
    else if(*choix==4){
        do{
            printf("\033[1;35m");
            printf("\n--------------------------------------------------\n");
            printf("              👥 FILTRE : GENRE\n");
            printf("--------------------------------------------------\n");
            printf("\033[0m");
            printf("  \033[1;33m[1]\033[0m Homme\n");
            printf("  \033[1;33m[2]\033[0m Femme\n");
            printf("  \033[1;33m[0]\033[0m Non révélé\n");
            printf("\033[1;35m--------------------------------------------------\033[0m\n");
            printf("  Saisissez votre choix : ");
            
            if (scanf("%d", filtre_genre)!=1) {
                printf("\033[1;31m  [Erreur] Veuillez entrer un nombre entier.\033[0m\n");
                viderBuffer();
                *filtre_genre=-1;
            } else {
                viderBuffer();
                if(*filtre_genre<0 || *filtre_genre>2){
                    printf("\033[1;31m  [Erreur] Genre invalide (0 à 2).\033[0m\n");
                }
            }
        }while(*filtre_genre<0 || *filtre_genre>2); 
    }
    else if(*choix==5){
        do{
            printf("\033[1;35m");
            printf("\n--------------------------------------------------\n");
            printf("        👥 INTERSECTION : 1/2 - GENRE\n");
            printf("--------------------------------------------------\n");
            printf("\033[0m");
            printf("  \033[1;33m[1]\033[0m Homme\n");
            printf("  \033[1;33m[2]\033[0m Femme\n");
            printf("  \033[1;33m[0]\033[0m Non révélé\n");
            printf("\033[1;35m--------------------------------------------------\n");
            printf("\033[0m");
            printf("   Saisissez le genre : ");
            
            if (scanf("%d", filtre_genre)!=1) {
                printf("\033[1;31m  [Erreur] Veuillez entrer un nombre entier.\033[0m\n");
                viderBuffer();
                *filtre_genre=-1;
            } else {
                viderBuffer();
                if(*filtre_genre<0 || *filtre_genre>2){
                    printf("\033[1;31m  [Erreur] Genre invalide (0 à 2).\033[0m\n");
                }
            }
        }while(*filtre_genre<0 || *filtre_genre>2); 
        
        do{
            printf("\033[1;35m");
            printf("\n--------------------------------------------------\n");
            printf("      🚘 INTERSECTION : 2/2 - TYPE D'USAGER\n");
            printf("--------------------------------------------------\n");
            printf("\033[0m");
            printf("  \033[1;33m[1]\033[0m Conducteur\n");
            printf("  \033[1;33m[2]\033[0m Passager\n");
            printf("  \033[1;33m[3]\033[0m Piéton\n");
            printf("\033[1;35m--------------------------------------------------\n");
            printf("\033[0m");
            printf("   Saisissez le type d'usager : ");
            
            if (scanf("%d", filtre_type) != 1) {
                printf("\033[1;31m  [Erreur] Veuillez entrer un nombre entier.\033[0m\n");
                viderBuffer();
                *filtre_type=-1;
            } else {
                viderBuffer();
                if(*filtre_type<1 || *filtre_type>3){
                    printf("\033[1;31m  [Erreur] Type invalide (1 à 3).\033[0m\n");
                }
            }
        }while(*filtre_type<1 || *filtre_type>3);           
    }
     printf("\033[0m");
    printf("\n"); 
}


/*void menu(int* choix, int* filtre_genre, int* filtre_type, int* intervalle){ // pn utilise des pointeurs afin de récupérer les valeurs renseigné pour les utiliser dans affichePyramide
	if(choix==NULL || filtre_genre==NULL || filtre_type==NULL || intervalle==NULL){ // verification des pointeurs
        return;
    }
	
    // Affiche les choix possibles.
	do{
		printf("\n===== MENU PYRAMIDE DES AGES =====\n");
		printf("1 - Statistiques par genre\n");
		printf("2 - Statistiques par type d'usager\n");
		printf("3 - Un type d'usager precis\n");
		printf("4 - Un genre precis\n");
		printf("5 - Intersection genre et type\n");
		printf("Votre choix : ");
		if(scanf("%d", choix)!=1){
			printf("Erreur : veuillez entrer un nombre entier.\n");
			viderBuffer();
			*choix=-1;
		}else{
			viderBuffer();
			if(*choix<1 || *choix>5){
				printf("Erreur : choix invalide (1 a 5).\n");
			}
		}
	}while(*choix<1 || *choix>5);

	do{
		printf("Saisir l'intervalle d'age que vous voulez consulter (1 a 100) : ");
		if(scanf("%d", intervalle)!=1){
			printf("Erreur : veuillez entrer un nombre entier.\n");
			viderBuffer();
			*intervalle=0;
		}else{
			viderBuffer();
			if(*intervalle<=0 || *intervalle>100){
				printf("Erreur : intervalle invalide (1 a 100).\n");
			}
		}
	}while(*intervalle<=0 || *intervalle>100);

	// choix filtres nécessaires
		if(*choix==3){
			do{
			printf("1 - Conducteur \n"); 
			printf("2 - Passager \n"); 
			printf("3 - Piéton \n"); 
			printf(" Saisissez le type d'usager que vous voulez consulter: \n");
			if (scanf("%d", filtre_type) != 1) {
			    printf("Erreur : veuillez entrer un nombre entier.\n");
			    viderBuffer();
			    *filtre_type=-1;
			} 
			else {
    			viderBuffer();
			}
			}while(*filtre_type<1 || *filtre_type>3); 
		}
		else if(*choix==4){
			do{
				printf("1 - Homme \n"); 
				printf("2 - Femme \n"); 
				printf("0 - Non révélé \n"); 
				printf(" Saisissez le genre que vous voulez consulter: \n");
				if (scanf("%d", filtre_genre)!=1) {
				    printf("Erreur : veuillez entrer un nombre entier.\n");
				    viderBuffer();
				    *filtre_genre=-1;
				} 
				else{
    				viderBuffer();
				}
			}while(*filtre_genre<0 || *filtre_genre>2); 
		}
    		else if(*choix==5){
				do{
					printf("1 - Homme \n"); 
					printf("2 - Femme \n"); 
					printf("0 - Non révélé \n"); 
					printf(" Saisissez le genre que vous voulez consulter: \n");
					if (scanf("%d", filtre_genre)!=1) {
					    printf("Erreur : veuillez entrer un nombre entier.\n");
					    viderBuffer();
					    *filtre_genre=-1;
					} 
					else{
	    				viderBuffer();
					}
				}while(*filtre_genre<0 || *filtre_genre>2); 
				do{
					printf("1 - Conducteur \n"); 
					printf("2 - Passager \n"); 
					printf("3 - Piéton \n"); 
					printf(" Saisissez le type d'usager que vous voulez consulter: \n");
					if (scanf("%d", filtre_type) != 1) {
					    printf("Erreur : veuillez entrer un nombre entier.\n");
					    viderBuffer();
					    *filtre_type=-1;
					} 
					else {
		    			viderBuffer();
					}
					}while(*filtre_type<1 || *filtre_type>3); 			
		}
	printf(" \n"); 
}*/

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
void lancerAgeData(const char* nom_fichier){
	if(nom_fichier==NULL || nom_fichier[0]=='\0'){
		printf("Erreur : nom de fichier invalide\n");
		exit(2);
	}
    Chainon* pliste=NULL;
	FILE* fi=fopen(nom_fichier, "r"); 
	if(fi==NULL){
		printf("erreur ouverture fichier\n");
		exit(2); 
	}
	int a,b,c,d,e,f,g,h,i;
	char temp[1000]; 
	fgets(temp, 999, fi);
	while(fscanf(fi, "%d;%d;%d;%d;%d;%d;%d;%d;%d",&a,&b,&c,&d,&e,&f,&g,&h,&i)==9){
		int age=a-h;      
		int genre=g;     
		int type_usager=e;
		if (age >= 0 && age <= 130) { // On filtre les âges valides uniquement
			pliste = insertCroissant(pliste, age, genre, type_usager);
		}
	}
	fclose(fi); 
	// affichage de l'accueil 
	afficherAccueilAgeData(); 
	//menu avc les filtres
	int choix=1;
	while(choix==1){
		int filtre_type=-1;
		int filtre_genre=-1;
		int mode=0;
		int intervalle=0;
		
		menu(&mode, &filtre_genre, &filtre_type, &intervalle);

		Compteurs compteurs;
		for(int j=0; j<3; j++) {
			compteurs.stats_par_genre[j].conducteur=0;
			compteurs.stats_par_genre[j].passager=0;
			compteurs.stats_par_genre[j].pieton=0;
		}
		compteurs.tranche_actuelle=-1;
		
		printf("\033[1;36m");
		printf("  ====================================\n");
		printf("          PYRAMIDE DES AGES\n");
		printf("  ====================================\n");
		printf("\033[0m");
		afficherPyramideIntersection(pliste, mode, filtre_genre, filtre_type, intervalle, &compteurs);
		afficherStatsTranche(&compteurs, mode, filtre_genre, filtre_type, intervalle);

		do{
			printf("\nVoulez-vous consulter une autre pyramide ? (1 pour oui, 0 pour quitter) : ");
			if(scanf("%d", &choix)!=1) {
				printf("Erreur : entrez 1 ou 0.\n");
				viderBuffer();
				choix=-1;
			} 
			else{
				viderBuffer();
				if(choix!=1 && choix!=0){
					printf("Erreur : tapez 1 pour continuer ou 0 pour quitter.\n");
				}
			}
		}while(choix!=1 && choix!=0);
	}
	printf("\033[1;36m");
    printf("\n==================================================\n");
    printf("                FIN DU PROGRAMME\n");
    printf("==================================================\n");
    printf("\033[0m");
	libererListe(pliste);
	return;
}
	
