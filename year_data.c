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


void lancerYearData(const char* nom_fichier){
	if(nom_fichier==NULL || nom_fichier[0]=='\0'){
		printf("Erreur : nom de fichier invalide\n");
		exit(2);
	}
	Annee tab_donnee[20];
	initialiserTab(tab_donnee);  
	FILE* fi=fopen(nom_fichier, "r"); 
	if(fi==NULL){
		exit(2); 
	}
	int a,b,c,d,e,f,g,h,i; 
	char temp[1000]; 
	if(fgets(temp, sizeof(temp), fi)==NULL) {
        printf("Erreur : le fichier '%s' est vide ou illisible.\n", nom_fichier);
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
	int choix=1;
	
   while (choix==1) { // Boucle de consultation : repete jusqu'a ce que l'utilisateur saisisse 0 pour quitter
        int x=0;
	   
        // Saisie securisee de l'annee a consulter
        do {
            printf("Saisissez l'annee que vous voulez consulter de 2005 à 2024 : \n");
            if (scanf("%d", &x) != 1) {
                printf("Erreur : saisie invalide, entrez un nombre.\n");
                viderBuffer();
            } 
			else{
                viderBuffer();
                if(x<2005 || x>2024){
                    printf("Erreur : l'annee doit etre entre 2005 et 2024.\n");
                }
            }
        } while(x<2005 || x>2024);
	   
		// affcihage
        int indice=x-2005;
        printf("le nb total d'accident en %d est %d\n", x, tab_donnee[indice].nb_total_accident);
        printf("le nb de victimes indemnes en %d est: %d \n", x, tab_donnee[indice].indemne);
        printf("le nb de victimes mortes en %d est: %d \n", x, tab_donnee[indice].mort);
        printf("le nb de victimes blessees gravement en %d est: %d \n", x, tab_donnee[indice].blesse_grave);
        printf("le nb de victimes blessees legerement en %d est: %d \n", x, tab_donnee[indice].blesse_leger);

        // Choix pour refaire (1) ou quitter (0)
        do {
            printf("Voulez-vous consulter une autre annee ? (1 pour oui, 0 pour quitter) : \n");
            if (scanf("%d", &choix)!=1) {
                printf("Erreur : entrez 1 ou 0.\n");
                viderBuffer();
                choix=-1;
            } else {
                viderBuffer();
                if (choix!=1 && choix!=0) {
                    printf("Erreur : tapez 1 pour continuer ou 0 pour quitter.\n");
                }
            }
        } while (choix!=1 && choix!=0);
    }
	return;  
}
