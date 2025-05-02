#include "planner.h"

extern int guiMain(void); // Declaration of the guiMain function from gui1.c

// Define the global variables
Seance planning[MAX_SEANCES];
int nbSeances = 0;

// === Ajouter une séance ===
void ajouterSeance(const char* matiere, const char* date, int duree, int priorite) {
    if (nbSeances >= MAX_SEANCES) {
        printf("Le planning est plein !\n");
        return;
    }

    // Validate the date
    int jour, mois, annee;
    if (sscanf(date, "%2d/%2d/%4d", &jour, &mois, &annee) != 3 || annee < 1000) {
        printf("Format de date invalide. Veuillez entrer une date au format JJ/MM/AAAA.\n");
        return;
    }

    if (mois < 1 || mois > 12 || jour < 1 || jour > 31) {
        printf("Date invalide. Assurez-vous que le jour et le mois sont corrects.\n");
        return;
    }

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0)) {
        daysInMonth[1] = 29; // Leap year adjustment for February
    }
    if (jour > daysInMonth[mois - 1]) {
        printf("Date invalide. Le jour dépasse le nombre de jours dans le mois.\n");
        return;
    }

    // Add the session to the planning
    strcpy(planning[nbSeances].matiere, matiere);
    strcpy(planning[nbSeances].date, date);
    planning[nbSeances].duree = duree;
    planning[nbSeances].priorite = priorite;

    nbSeances++;
    printf("Séance ajoutée avec succès.\n");
}

// Original function for console input
void ajouterSeanceConsole() {
    if (nbSeances >= MAX_SEANCES) {
        printf("Le planning est plein !\n");
        return;
    }

    printf("Matiere : ");
    scanf(" %[^\n]", planning[nbSeances].matiere);

    printf("Date (JJ/MM/AAAA) : ");
    scanf("%10s", planning[nbSeances].date);

    // Validation du format de la date
    int jour, mois, annee;
    if (sscanf(planning[nbSeances].date, "%2d/%2d/%4d", &jour, &mois, &annee) != 3 || annee < 1000) {
        printf("Format de date invalide. Veuillez entrer une date au format JJ/MM/AAAA.\n");
        return;
    }

    printf("Duree (en minutes) : ");
    scanf("%d", &planning[nbSeances].duree);

    printf("Priorite (1 a 5) : ");
    scanf("%d", &planning[nbSeances].priorite);

    nbSeances++;
    printf("Seance ajoutee avec succes.\n");
}

// === Afficher le planning ===
void afficherPlanning() {
    if (nbSeances == 0) {
        printf("Aucune seance planifiee.\n");
        return;
    }

    printf("\n--- PLANNING COMPLET ---\n");
    for (int i = 0; i < nbSeances; i++) {
        printf("%d. %s | %s | %d min | Priorite %d\n",
               i + 1,
               planning[i].matiere,
               planning[i].date,
               planning[i].duree,
               planning[i].priorite);
    }
}

// === Sauvegarder dans un fichier ===
void sauvegarderPlanning() {
    FILE *f = fopen("planning.txt", "w");
    if (f == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return;
    }

    for (int i = 0; i < nbSeances; i++) {
        fprintf(f, "%s;%s;%d;%d\n",
                planning[i].matiere,
                planning[i].date,
                planning[i].duree,
                planning[i].priorite);
    }

    fclose(f);
    printf("Planning sauvegarde dans 'planning.txt'.\n");
}

// === Charger depuis un fichier ===
void chargerPlanning() {
    FILE *f = fopen("planning.txt", "r");
    if (f == NULL) {
        printf("Aucun fichier de sauvegarde trouve.\n");
        return;
    }

    nbSeances = 0;
    while (fscanf(f, " %49[^;];%10[^;];%d;%d\n",
                  planning[nbSeances].matiere,
                  planning[nbSeances].date,
                  &planning[nbSeances].duree,
                  &planning[nbSeances].priorite) == 4) {
        nbSeances++;
    }

    fclose(f);
    printf("Planning charge depuis 'planning.txt'.\n");
}

// === Supprimer une séance ===
void supprimerSeance(int index) {
    if (index < 0 || index >= nbSeances) {
        printf("Index invalide.\n");
        return;
    }

    for (int i = index; i < nbSeances - 1; i++) {
        planning[i] = planning[i + 1];
    }
    nbSeances--;
    printf("Seance supprimee avec succes.\n");
}

// Original function for console input
void supprimerSeanceConsole() {
    if (nbSeances == 0) {
        printf("Aucune seance a supprimer.\n");
        return;
    }

    int index;
    afficherPlanning();
    printf("Numero de la seance a supprimer : ");
    scanf("%d", &index);

    if (index < 1 || index > nbSeances) {
        printf("Numero invalide.\n");
        return;
    }

    supprimerSeance(index - 1);
}

// === Modifier une séance ===
void modifierSeance(int index, const char* matiere, const char* date, int duree, int priorite) {
    if (index < 0 || index >= nbSeances) {
        printf("Index invalide.\n");
        return;
    }

    strcpy(planning[index].matiere, matiere);
    strcpy(planning[index].date, date);
    planning[index].duree = duree;
    planning[index].priorite = priorite;
    
    printf("Seance modifiee avec succes.\n");
}

// Original function for console input
void modifierSeanceConsole() {
    if (nbSeances == 0) {
        printf("Aucune seance a modifier.\n");
        return;
    }

    int choixRecherche;
    printf("Modifier une seance par :\n");
    printf("1. Date\n");
    printf("2. Matiere\n");
    printf("Votre choix : ");
    scanf("%d", &choixRecherche);

    int indices[100]; // indices des séances trouvées
    int nbTrouvees = 0;

    if (choixRecherche == 1) {
        char dateRecherche[11];
        printf("Entrez la date (JJ/MM/AAAA) : ");
        scanf("%s", dateRecherche);

        for (int i = 0; i < nbSeances; i++) {
            if (strcmp(planning[i].date, dateRecherche) == 0) {
                indices[nbTrouvees++] = i;
            }
        }
    } else if (choixRecherche == 2) {
        char matiereRecherchee[100];
        printf("Entrez la matiere : ");
        scanf(" %[^\n]", matiereRecherchee);

        for (int i = 0; i < nbSeances; i++) {
            if (strcmp(planning[i].matiere, matiereRecherchee) == 0) {
                indices[nbTrouvees++] = i;
            }
        }
    } else {
        printf("Choix invalide.\n");
        return;
    }

    if (nbTrouvees == 0) {
        printf("Aucune seance correspondante.\n");
        return;
    }

    printf("\nSeances trouvees :\n");
    for (int i = 0; i < nbTrouvees; i++) {
        int idx = indices[i];
        printf("%d. %s - %s - %d minutes - Priorite %d\n", i + 1, planning[idx].matiere, planning[idx].date, planning[idx].duree, planning[idx].priorite);
    }

    int choixSeance;
    printf("Quelle seance voulez-vous modifier ? (1 a %d) : ", nbTrouvees);
    scanf("%d", &choixSeance);

    if (choixSeance < 1 || choixSeance > nbTrouvees) {
        printf("Choix invalide.\n");
        return;
    }

    int index = indices[choixSeance - 1];

    int champ;
    printf("Quel champ voulez-vous modifier ?\n");
    printf("1. Matiere\n");
    printf("2. Date\n");
    printf("3. Duree\n");
    printf("4. Priorite\n");
    printf("Votre choix : ");
    scanf("%d", &champ);

    switch (champ) {
        case 1:
            printf("Nouvelle matiere : ");
            scanf(" %[^\n]", planning[index].matiere);
            break;
        case 2:
            printf("Nouvelle date (JJ/MM/AAAA) : ");
            scanf("%s", planning[index].date);
            break;
        case 3:
            printf("Nouvelle duree (en minutes) : ");
            scanf("%d", &planning[index].duree);
            break;
        case 4:
            printf("Nouvelle priorite (1 a 5) : ");
            scanf("%d", &planning[index].priorite);
            break;
        default:
            printf("Champ invalide.\n");
            return;
    }

    printf("Seance modifiee avec succes.\n");
}

// === Rechercher une séance par matière ===
void rechercherSeanceParMatiere(const char* matiere, int* resultats, int* nbResultats) {
    *nbResultats = 0;
    
    for (int i = 0; i < nbSeances; i++) {
        if (strstr(planning[i].matiere, matiere) != NULL) {
            resultats[(*nbResultats)++] = i;
        }
    }
}

// Original function for console output
void rechercherSeanceParMatiereConsole() {
    if (nbSeances == 0) {
        printf("Aucune seance dans le planning.\n");
        return;
    }

    char recherche[50];
    printf("Entrez le nom de la matiere a rechercher : ");
    scanf(" %[^\n]", recherche);

    int resultats[MAX_SEANCES];
    int nbResultats = 0;
    
    rechercherSeanceParMatiere(recherche, resultats, &nbResultats);

    if (nbResultats == 0) {
        printf("Aucune seance trouvee pour '%s'.\n", recherche);
        return;
    }
    
    for (int i = 0; i < nbResultats; i++) {
        int idx = resultats[i];
        printf("%d. %s | %s | %d min | Priorite %d\n",
               idx + 1,
               planning[idx].matiere,
               planning[idx].date,
               planning[idx].duree,
               planning[idx].priorite);
    }
}

// === Rechercher une séance par date ===
void rechercherSeanceParDate(const char* date, int* resultats, int* nbResultats) {
    *nbResultats = 0;
    
    for (int i = 0; i < nbSeances; i++) {
        if (strcmp(planning[i].date, date) == 0) {
            resultats[(*nbResultats)++] = i;
        }
    }
}

// Original function for console output
void rechercherSeanceParDateConsole() {
    if (nbSeances == 0) {
        printf("Aucune seance dans le planning.\n");
        return;
    }

    char dateRecherchee[11];
    printf("Entrez la date (JJ/MM/AAAA) a rechercher : ");
    scanf("%s", dateRecherchee);

    int resultats[MAX_SEANCES];
    int nbResultats = 0;
    
    rechercherSeanceParDate(dateRecherchee, resultats, &nbResultats);

    if (nbResultats == 0) {
        printf("Aucune seance trouvee pour la date '%s'.\n", dateRecherchee);
        return;
    }
    
    for (int i = 0; i < nbResultats; i++) {
        int idx = resultats[i];
        printf("%d. %s | %s | %d min | Priorite %d\n",
               idx + 1,
               planning[idx].matiere,
               planning[idx].date,
               planning[idx].duree,
               planning[idx].priorite);
    }
}

// === Menu de recherche ===
void menuRecherche() {
    int choixRecherche;
    printf("\n=== MENU RECHERCHE ===\n");
    printf("1. Rechercher par matiere\n");
    printf("2. Rechercher par date\n");
    printf("Votre choix : ");
    scanf("%d", &choixRecherche);

    switch (choixRecherche) {
        case 1: rechercherSeanceParMatiereConsole(); break;
        case 2: rechercherSeanceParDateConsole(); break;
        default: printf("Choix invalide.\n"); break;
    }
}

// Fonction de tri par priorité (tri croissant)
void trierParPriorite() {
    for (int i = 0; i < nbSeances - 1; i++) {
        for (int j = i + 1; j < nbSeances; j++) {
            if (planning[i].priorite > planning[j].priorite) {
                Seance temp = planning[i];
                planning[i] = planning[j];
                planning[j] = temp;
            }
        }
    }
}

// Fonction de comparaison de dates
int comparerDates(const char* date1, const char* date2) {
    struct tm tm1 = {0}, tm2 = {0};
    if (sscanf(date1, "%d/%d/%d", &tm1.tm_mday, &tm1.tm_mon, &tm1.tm_year) != 3 ||
        sscanf(date2, "%d/%d/%d", &tm2.tm_mday, &tm2.tm_mon, &tm2.tm_year) != 3) {
        printf("Erreur de format de date.\n");
        return 0;
    }
    tm1.tm_mon -= 1; 
    tm1.tm_year -= 1900; 
    tm2.tm_mon -= 1;
    tm2.tm_year -= 1900;
    time_t t1 = mktime(&tm1);
    time_t t2 = mktime(&tm2);
    return difftime(t1, t2);
}

// Fonction de tri par date (chronologique)
void trierParDate() {
    for (int i = 0; i < nbSeances - 1; i++) {
        for (int j = i + 1; j < nbSeances; j++) {
            if (comparerDates(planning[i].date, planning[j].date) > 0) {
                Seance temp = planning[i];
                planning[i] = planning[j];
                planning[j] = temp;
            }
        }
    }
}

// Sous-menu d'affichage
void afficherPlanningAvecOptions() {
    if (nbSeances == 0) {
        printf("Aucune seance planifiee.\n");
        return;
    }

    int choix;
    printf("\n--- Affichage du planning ---\n");
    printf("1. Affichage normal\n");
    printf("2. Affichage trie par priorite\n");
    printf("3. Affichage trie par date\n");
    printf("Votre choix : ");
    scanf("%d", &choix);

    switch (choix) {
        case 2: trierParPriorite(); break;
        case 3: trierParDate(); break;
        case 1: break;
        default: printf("Choix invalide. Affichage normal.\n");
    }

    printf("\n--- PLANNING ---\n");
    for (int i = 0; i < nbSeances; i++) {
        printf("%d. %s | %s | %d min | Priorite %d\n",
               i + 1,
               planning[i].matiere,
               planning[i].date,
               planning[i].duree,
               planning[i].priorite);
    }
}

// === Menu principal ===
void menuPrincipal() {
    int choix;
    do {
        printf("\n=== MENU ===\n");
        printf("1. Ajouter une seance\n");
        printf("2. Afficher le planning\n");
        printf("3. Sauvegarder le planning\n");
        printf("4. Charger le planning\n");
        printf("5. Supprimer une seance\n");
        printf("6. Modifier une seance\n");
        printf("7. Rechercher une seance\n");
        printf("8. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: ajouterSeanceConsole(); break;
            case 2: afficherPlanning(); break;
            case 3: sauvegarderPlanning(); break;
            case 4: afficherPlanningAvecOptions(); break;
            case 5: supprimerSeanceConsole(); break;
            case 6: modifierSeanceConsole(); break;
            case 7: menuRecherche(); break;
            case 8: printf("Fermeture du programme. A bientot !\n"); break;
            default: printf("Choix invalide. Reessayez.\n");
        }
    } while (choix != 8);
}

// === Fonction principale ===
int main(int argc, char* argv[]) {
    // If you want to keep the option to run in console mode:
    if (argc > 1 && strcmp(argv[1], "--console") == 0) {
        chargerPlanning(); // Chargement automatique
        menuPrincipal();
        return 0;
    } else {
        // Run in GUI mode
        return guiMain();
    }
}