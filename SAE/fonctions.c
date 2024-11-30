#include <stdio.h>
#include "fonctions.h"
#define chemin "annuaire_exemple.csv"


void extrait_prenom(FILE* annuaire, char* prenom){
    int i = 0;
    char carac = fgetc(annuaire);
    while (carac != ',' && carac != EOF){
        prenom[i] = carac;
        i++;
        carac = fgetc(annuaire);
    }
}

void extrait_nom(FILE* annuaire, char* nom){
    int i = 0;
    char carac = fgetc(annuaire);
    while (carac != ',' && carac != EOF){
        carac = fgetc(annuaire);
    }
    carac = fgetc(annuaire);
    while (carac != ',' && carac != EOF){
        nom[i] = carac;
        i++;
        carac = fgetc(annuaire);
    }
}
