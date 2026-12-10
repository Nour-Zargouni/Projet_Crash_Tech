// verifier tt les securite
// verifier d'avoir tt free et close le fichier
// tt bien commenter
// ajt buffer
// ajt void liberer
# include"biblio.h"
#include"year_data.h"

void viderBuffer() { // Vide le buffer d'entrée (stdin) en lisant et ignorant tous les caractères restants
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void initialiserTab(Annee tab[]){ // initialise le tableau 
	for(int i=0; i<20; i++){
		tab[i].year=2005+i; 
		tab[i].nb_total_accident=0; 
		tab[i].indemne=0; 
		tab[i].mort=0; 
		tab[i].blesse_leger=0; 
		tab[i].blesse_grave=0; 
	}
}

void affichageAccueil1(){ // affichage de l'accueil
    printf("\033[1;36m");
    printf("\n");
    printf("  ==================================================\n");
    printf("                                                    \n");
    printf("                 🚗  ROAD DATA  🚗                    \n");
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

    printf("\033[1;36m");
    printf("\n  ==================================================\n");
    printf("\033[0m");

    printf("\n            BIENVENUE SUR NOTRE PROGRAMME !\n");
    printf("\n          🚘 Consultez les statistiques routieres\n");

    printf("\033[1;36m");
    printf("\n  ==================================================\n\n");
    printf("\033[0m");
}
void afficherBilan1(Annee tab[], int indice, int x){
    printf("\n");
    // Titre du bilan
    printf("\033[1;36m");
    printf("==================================================\n");
    printf("              🚗 ROAD DATA 🚗\n");
    printf("==================================================\n");
    printf("\033[0m");

    printf("\033[1;35m");
    printf("\n           📊 BILAN DE L'ANNEE %d\n", x);
    printf("\033[0m");

    printf("\033[1;36m");
    printf("\n--------------------------------------------------\n");
    printf("\033[0m");

    // Nombre total d'accidents
    printf("\n       🚘 NOMBRE TOTAL D'ACCIDENTS : %d\n",
           tab[indice].nb_total_accident);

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
    printf("\n  🔴 Victimes décédées : %d\n",
           tab[indice].mort);
    printf("\033[0m");

    // Blessés graves
    printf("\033[1;33m");
    printf("\n  🟠 Blessés graves : %d\n",
           tab[indice].blesse_grave);
    printf("\033[0m");

    // Blessés légers
    printf("\033[1;35m");
    printf("\n  🟣 Blessés légers : %d\n",
           tab[indice].blesse_leger);
    printf("\033[0m");

    printf("\033[1;36m");
    printf("\n==================================================\n");
    printf("                 FIN DU BILAN\n");
    printf("==================================================\n");
    printf("\033[0m");
}



void lancerYearData(const char* nom_fichier){
	Annee tab_donnee[20];
	initialiserTab(tab_donnee);  
	FILE* fi=fopen(nom_fichier, "r"); 
	if(fi==NULL){
		printf("⚠️ Erreur : fichier n'existe pas ⚠️\n");
		exit(2); 
	}
	int a,b,c,d,e,f,g,h,i; 
	char temp[1000]; 
	if(fgets(temp, sizeof(temp), fi)==NULL) {
	printf("\033[1;31m");
        printf("⚠️ Erreur : le fichier '%s' est vide ou illisible ⚠️\n", nom_fichier);
        printf("\033[0m");
        fclose(fi);
        return;
    }
	while(fscanf(fi, "%d;%d;%d;%d;%d;%d;%d;%d;%d",&a,&b,&c,&d,&e,&f,&g,&h,&i)==9){
		if(a<2005 || a>2024){
			fclose(fi);
			exit(4); 
		}
		if(f==1){
			 tab_donnee[a-2005].indemne++; 
		}
		else if(f==2){
			 tab_donnee[a-2005].mort++; 
		}
		else if(f==3){
			 tab_donnee[a-2005].blesse_grave++; 
		}
		else{
			 tab_donnee[a-2005].blesse_leger++; 
		}
		if(tab_donnee[a-2005].nb_total_accident<b){
			tab_donnee[a-2005].nb_total_accident=b; 
		}
	}
	fclose(fi);
	affichageAccueil1(); 
	int choix=1;
   while(choix==1){ // Boucle de consultation : repete jusqu'a ce que l'utilisateur saisisse 0 pour quitter
        int x=0; 
        // Saisie securisee de l'annee a consulter
        do {
            printf("\n"); 
            printf("Saisissez l'année que vous voulez consulter de 2005 à 2024 : \n");
            printf("\n"); 
            if (scanf("%d", &x) != 1) {
            	printf("\033[1;31m");
                printf("⚠️ Erreur : saisie invalide, entrez un nombre ⚠️\n");
                printf("\033[0m");
                viderBuffer();
            } 
			else{
                viderBuffer();
                if(x<2005 || x>2024){
                    printf("\033[1;31m");
                    printf("⚠️ Erreur : l'année doit être entre 2005 et 2024 ⚠️\n");
                    printf("\033[0m");
                }
            }
        } while(x<2005 || x>2024);
	   
	// affichage du bilan 
        int indice=x-2005;
        afficherBilan1(tab_donnee, indice, x); 
        /*printf("le nombre total d'accident en %d est: %d\n", x, tab_donnee[indice].nb_total_accident);
        printf("le nombre de victimes indemnes en %d est: %d \n", x, tab_donnee[indice].indemne);
        printf("le nombre de victimes mortes en %d est: %d \n", x, tab_donnee[indice].mort);
        printf("le nombre de victimes blessees gravement en %d est: %d \n", x, tab_donnee[indice].blesse_grave);
        printf("le nombre de victimes blessees legerement en %d est: %d \n", x, tab_donnee[indice].blesse_leger);*/

        // Choix pour refaire (1) ou quitter (0)
        do {
       	printf("\n"); 
            printf("Voulez-vous consulter une autre année ? (1 pour oui, 0 pour quitter) : \n");
            if (scanf("%d", &choix)!=1) {
            	printf("\033[1;31m");
                printf("⚠️ Erreur : entrez 1 ou 0 ⚠️\n");
                printf("\033[0m");
                viderBuffer();
                choix=-1;
            } else {
                viderBuffer();
                if (choix!=1 && choix!=0) {
                    printf("\033[1;31m");
                    printf("⚠️ Erreur : tapez 1 pour continuer ou 0 pour quitter ⚠️\n");
                    printf("\033[0m");
                }
            }
        } while (choix!=1 && choix!=0);
    printf("\033[1;36m");
    printf("\n==================================================\n");
    printf("                FIN DU PROGRAMME\n");
    printf("==================================================\n");
    printf("\033[0m");
    }
	return;  
}
