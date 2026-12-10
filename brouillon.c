
void afficherTitreMenu() {

    printf("\033[1;35m");
    printf("\n");
    printf("==================================================\n");
    printf("                 ⚙️ MENU D'ANALYSE\n");
    printf("==================================================\n");
    printf("\033[0m");

    printf("\033[1;36m");
    printf("\n       Choisissez les statistiques a consulter !\n");
    printf("\033[0m");
}


void afficherAccueilAgeData() {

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

    printf("\033[1;37m");
    printf("\n          BIENVENUE DANS AGE DATA ! 👋\n\n");
    printf("\033[0m");
}


void afficherVictime(Vehicule* v) {

    if(v == NULL) {
        return;
    }

    Victime* vic = v->liste_victime;
    int num = 1;

    // Compter le nombre de victimes
    int total = 0;
    Victime* p = vic;

    while(p != NULL) {
        total++;
        p = p->suivant;
    }

    printf("\n\033[1;32m");
    printf("  👥 VICTIMES : %d\n", total);
    printf("  ----------------------------------------\n");
    printf("\033[0m");

    if(vic == NULL) {
        printf("\033[1;37m");
        printf("  Aucune victime enregistree (0).\n");
        printf("\033[0m");
        return;
    }

    while(vic != NULL) {

        printf("\033[1;36m");
        printf("\n  👤 VICTIME %d\n", num);
        printf("\033[0m");

        // Age
        printf("  Age : ");
        if(vic->age != -1) {
            printf("%d ans\n", vic->age);
        }
        else {
            printf("Non renseigne\n");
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
                printf("Non renseigne\n");
                break;
        }

        // Severite
        printf("  Severite : ");

        switch(vic->severite) {
            case 1:
                printf("\033[1;32mIndemne\033[0m\n");
                break;
            case 2:
                printf("\033[1;31mDecede\033[0m\n");
                break;
            case 3:
                printf("\033[1;31mBlesse grave\033[0m\n");
                break;
            case 4:
                printf("\033[1;33mBlesse leger\033[0m\n");
                break;
            default:
                printf("Non renseignee\n");
                break;
        }

        printf("  ----------------------------------------\n");

        vic = vic->suivant;
        num++;
    }
}



void afficherAccident(pArbre pliste, long long accident_id) {

    if(pliste == NULL) {
        printf("\033[1;31m");
        printf("\n🚨 Aucun accident enregistre.\n");
        printf("\033[0m");
        return;
    }

    pArbre p1 = rechercherAccident(pliste, accident_id);

    if(p1 == NULL) {
        printf("\033[1;31m");
        printf("\n🚨 Aucun accident ne correspond a la recherche.\n");
        printf("\033[0m");
        return;
    }

    // En-tete du resultat
    printf("\033[1;36m");
    printf("\n==================================================\n");
    printf("              🚗 ROAD DATA 🚗\n");
    printf("             🚨 ACCIDENT TROUVE\n");
    printf("==================================================\n");
    printf("\033[0m");

    printf("\033[1;33m");
    printf("\n  🆔 Identifiant : %lld\n", p1->accident_id);
    printf("\033[0m");

    printf("\033[1;36m");
    printf("\n--------------------------------------------------\n");
    printf("\033[0m");

    Vehicule* v = p1->liste_vehicule;
    int i = 1;

    while(v != NULL) {

        printf("\033[1;33m");
        printf("\n  🚘 VEHICULE %d\n", i);
        printf("  ========================================\n");
        printf("\033[0m");

        printf("  Identifiant : %d\n", v->vehicule_id);

        printf("\033[1;35m");
        printf("  📍 Type de trajet : ");
        printf("\033[0m");

        switch(v->type_trajet) {
            case -1:
            case 0:
                printf("Non renseigne\n");
                break;

            case 1:
                printf("Domicile -> travail\n");
                break;

            case 2:
                printf("Domicile -> ecole\n");
                break;

            case 3:
                printf("Courses\n");
                break;

            case 4:
                printf("Deplacement professionnel\n");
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





