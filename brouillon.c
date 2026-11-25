#include<stdio.h>
#include<stdlib.h>

// l'ASCII art pour l'affichage de la pyramide dans le terminal
// verifier la securité de tt le code depuis le debut
// ajt commentaire
 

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

Chainon* creationChainon(int age){ // fonction qui permet de créer un chainon contenant un tableau où chaque case correspond à un genre
    Chainon* nouveau=malloc(sizeof(Chainon)); 
    if(nouveau==NULL){
        exit(5); 
    }
    nouveau->age=age; 
    for(int i = 0; i < 3; i++) { // initialise toutes les cases à zéro 
        nouveau->stats_par_genre[i].conducteur = 0;
        nouveau->stats_par_genre[i].passager = 0;
        nouveau->stats_par_genre[i].pieton = 0;
    }
    nouveau->suivant=NULL; 
    return nouveau; 
}

int existeAge(Chainon* pliste, int age){ // va permettre à renseigner à l'utilisateur si l'âge qu'il cherche existe ou non 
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
    } else if (type_usager==2) {
        stats[genre].passager++;
    } else if (type_usager==3) {
        stats[genre].pieton++;
    }
}

Chainon* insertCroissant(Chainon* pliste, int age, int genre, int type_usager){ // permet d'insérer chaque chaînon correspondant à un age dans l'ordre croisant pour facilité l'affichage de la pyramide des âges
   // 1. Liste vide ou âge plus petit que la tête de liste
    if(pliste==NULL || age<pliste->age){
        Chainon* nouveau = creationChainon(age);
        incrementerStats(nouveau->stats_par_genre[genre], type_usager, genre);
        nouveau->suivant = pliste;
        return nouveau; // Devient la nouvelle tête
    }

    // 2. Si l'âge existe déjà en tête de liste
    if (pliste->age == age) {
        incrementerStats(pliste->stats_par_genre[genre], type_usager, genre);
        return pliste;
    }

    // 3. Parcours de la liste pour trouver la bonne position
    Chainon* p1 = pliste; 
    while (p1->suivant != NULL && p1->suivant->age < age) {
        p1 = p1->suivant; 
    }

    // 4. Vérifions si l'âge existe déjà sur le chaînon suivant
    if (p1->suivant != NULL && p1->suivant->age == age) {
        incrementerStats(p1->suivant->stats_par_genre[genre], type_usager, genre);
        return pliste;
    }

    // 5. S'il n'existe pas, on crée le nouveau chaînon et on l'insère après p1
    Chainon* nouveau = creationChainon(age);
    incrementerStats(nouveau->stats_par_genre[genre], type_usager, genre);
    
    nouveau->suivant = p1->suivant;
    p1->suivant = nouveau;

    return pliste;
}

void afficherPyramideIntersection(Chainon* pliste, int choix, int filtre_genre, int filtre_type) {
    // choix: par genre=1, par type d'usager=2, par type précis=3, par genre précis=4, intersection entre genre et type précis=5
    // filtre_genre: pas de filtre=-1, homme=1, femme=2, non révélé=0
    //filtre_type: pas de filtre=-1, conducteur=1, passager=2, piéton=3
    
    // Condition d'arrêt
    if (pliste == NULL) {
        return;
    }

    // Appel récursif (du plus vieux au plus jeune)
    afficherPyramideIntersection(pliste->suivant, choix, filtre_genre, filtre_type);

    printf("----------------------------------------\n");
    printf("Age : %d ans\n", pliste->age);

    // 1er cas: stats par âge pour tous les genres (tous types confondus)
    if(choix==1){
        for(int i=0; i<3; i++){
            int total=pliste->stats_par_genre[i].conducteur+pliste->stats_par_genre[i].passager+pliste->stats_par_genre[i].pieton;
            printf(" Genre %d : %d impliqués\n", i, total);
        }
    }
    
    // 2e cas: stats par âge pour les trois types (tous genres confondus)
    else if(choix==2){
        for(int i=1; i<=3; i++) {
            int total_type = 0;
            for (int i = 0; i < 3; i++) {
                if (t == 1) total_type += pliste->stats_par_genre[i].conducteur;
                else if (t == 2) total_type += pliste->stats_par_genre[i].passager;
                else if (t == 3) total_type += pliste->stats_par_genre[i].pieton;
            }
            printf("  -> Type %d : %d impliqués\n", t, total_type);
        }
    }

    // 3e cas: un type précis pour tous les genres
    else if (choix == 3) {
        int total_type = 0;
        for (int i = 0; i < 3; i++) {
            if (filtre_type == 1) total_type += pliste->stats_par_genre[i].conducteur;
            else if (filtre_type == 2) total_type += pliste->stats_par_genre[i].passager;
            else if (filtre_type == 3) total_type += pliste->stats_par_genre[i].pieton;
        }
        printf("  -> Type %d (tous genres) : %d impliqués\n", filtre_type, total_type);
    }
    
    // 4e cas: un genre précis pour tous les types
    else if (choix == 4) {
        int total_genre = pliste->stats_par_genre[filtre_genre].conducteur + 
                          pliste->stats_par_genre[filtre_genre].passager + 
                          pliste->stats_par_genre[filtre_genre].pieton;
        printf("  -> Genre %d (tous types) : %d impliqués\n", filtre_genre, total_genre);
    }
    
    // 5e cas : intersectionnalité (genre + type précis)
    else if (choix == 5) {
        int valeur = 0;
        if (filtre_type == 1) valeur = pliste->stats_par_genre[filtre_genre].conducteur;
        else if (filtre_type == 2) valeur = pliste->stats_par_genre[filtre_genre].passager;
        else valeur = pliste->stats_par_genre[filtre_genre].pieton;

        printf("  -> Filtre croisé (Genre %d, Type %d) : %d impliqués\n", filtre_genre, filtre_type, valeur);
    }
}

void menu(Chainon* pliste, int* choix, int* filtre_genre, int* filtre_type){
    
}

void libererListe(Chainon* pliste) {
    Chainon* courant = pliste;
    while (courant != NULL) {
        Chainon* temp = courant;
        courant = courant->suivant;
        free(temp); // On libère le chaînon actuel
    }
}

int main(int argc, char** argv){
	if(argc!=3){
		printf("erreur dans le nombre d'argument"); 
		exit(1); 
	}
    Chainon* pliste=NULL;
	FILE* fi=fopen("cy_crash_tech_big_shuffled.csv", "r"); 
	if(fi==NULL){
		exit(2); 
	}
	int a,b,c,d,e,f,g,h,i; 
	char temp[1000]; 
	fgets(temp, 999, fi);
	while(fscanf(fi, "%d;%d;%d;%d;%d;%d;%d;%d;%d",&a,&b,&c,&d,&e,&f,&g,&h,&i)==9){
	    int age=a-2005;      
        int genre=b;     
        int type_usager=c;
        pliste = insertCroissant(pliste, age, genre, type_usager);
	}
	fclose(fi); 
	// Afficher la pyramide des âges (du plus vieux au plus jeune)
	printf("=== PYRAMIDE DES AGES ===\n");

	//menu avc les filtres 
	int choix, filtre_genre, filtre_type;
	//par défaut
	filtre_type=-1; 
	filtre_genre=-1, 
	choix=0; 
	// affichage
	// liberation de la mémoire 
    return 0; 
}









