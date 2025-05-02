#ifndef PLANNER_H
#define PLANNER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEANCES 100

typedef struct {
    char matiere[50];
    char date[11]; // Format JJ/MM/AAAA
    int duree;
    int priorite;
} Seance;

// Global variables (declared as extern so they can be shared)
extern Seance planning[MAX_SEANCES];
extern int nbSeances;

// Function declarations from the original code
void ajouterSeance(const char* matiere, const char* date, int duree, int priorite);
void afficherPlanning(void);
void afficherPlanningAvecOptions(void);
void sauvegarderPlanning(void);
void chargerPlanning(void);
void supprimerSeance(int index);
void modifierSeance(int index, const char* matiere, const char* date, int duree, int priorite);
void rechercherSeanceParMatiere(const char* matiere, int* resultats, int* nbResultats);
void rechercherSeanceParDate(const char* date, int* resultats, int* nbResultats);
void trierParPriorite(void);
void trierParDate(void);
int comparerDates(const char* date1, const char* date2);

#endif // PLANNER_H