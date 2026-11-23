#include<stdio.h>

//age_data
// l'ASCII art pour l'affichage de la pyramide dans le terminal
// verifier la securité de tt le code depuis le debut
// ajt commentaire

typedef struct{ // Stocke les compteurs pour chaque type d'usager impliqué dans l'accident 
    int conducteur;
    int passager;
    int pieton;
}StatsUsagers; 

typedef struct chainon{ // nb d'age pas connu donc liste chainée + pratique 
    int age; 
    /* tableau de stats par genre pour pouvoir avoir l'interectionnalité de l'âge et du type d'usager si demandé
    indice 1: homme
    indice 2: femme
    indice 0: non révélé */
    StatsUsagers stats_par_genre[3]; 
    struct chainon* suivant; 
}Chainon; 

Chainon* creationChainon(int age){ 
    Chainon* nouveau=malloc(sizeof(Chainon)); 
    if(nouveau==NULL){
        exit(5); 
    }
    nouveau->age=age; 
    for(int i = 0; i < 3; i++) {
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

void incrementerStats(StatsUsagers stats[], int type_usager, int genre){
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
    if (pliste == NULL || pliste->age > age) {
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





