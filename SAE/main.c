#include <stdio.h>
#include "fonctions.h"
#define chemin "annuaire_exemple.csv"

int main(){
    FILE * annuaire = fopen(chemin, "w+");
    if (annuaire == NULL ){
        printf("Echec ouverture fichier \n");
    }
    return 0;
}
