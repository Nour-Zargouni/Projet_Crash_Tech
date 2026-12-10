#include"biblio.h"
#include"year_data.h"
#include"age_data.h"
#include"crash_data.h"


int main(int argc, char** argv){
    if(argc!=3){ // Vérifier qu'on a exactement 3 arguments 
    		printf("\033[1;31m");
    		printf("⚠️ erreur dans le nombre d'argument ⚠️\n");
    		printf("\033[0m"); 
    		printf("Usage : ./exec MODE nom_fichier.csv\n");
            printf("Modes disponibles : CRASH_DATA, YEAR_DATA, AGE_DATA\n");
    		exit(1); 
    	}
    if(argv[2]==NULL || argv[2][0]=='\0'){
    		printf("\033[1;31m");
		printf("⚠️ Erreur : nom de fichier invalide ⚠️\n");
		printf("\033[0m");
		return 1;
	}
	// affichage véhicule
       //  Regarder quel mode a été tapé dans argv[1] et appeler la bonne fonction
        if (strcmp(argv[1], "CRASH_DATA")==0) { // strcmp compare et renvoie 0 si identiques
            lancerCrashData(argv[2]);
        } 
        else if (strcmp(argv[1], "YEAR_DATA")==0){
            lancerYearData(argv[2]);
        } 
        else if (strcmp(argv[1], "AGE_DATA")==0){
            lancerAgeData(argv[2]);
        } 
        else {
            printf("\033[1;31m");
            printf("⚠️ Erreur : mode '%s' invalide ⚠️\n", argv[1]);
            printf("\033[0m");
            printf("Modes disponibles : CRASH_DATA, YEAR_DATA, AGE_DATA\n");
            return 1;
        }
        return 0; 
}
