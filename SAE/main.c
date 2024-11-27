#include <stdio.h>
#include <stdlib.h>
#include "fonctions.h"
#define chemin "annuaire_exemple.csv"

int main(){
    char ligne[100];
    FILE * annuaire = fopen(chemin, "r+"); //on doit mettre r+ et pas w+ car d'apres le cours, si le fichier existe son contenu est efface, sinon il est cree
    if (annuaire == NULL ){
        printf("Echec ouverture fichier \n");
        perror("fopen");
        exit(EXIT_FAILURE);
    }
    /*
    for (int i=0 ; i<600 ; i++) //affiche lettre par lettre le contenu de annuaire
        printf("%c ", fgetc(annuaire)) ;
    fclose(annuaire) ;*/


    fgets(ligne, 100, annuaire) ;
    printf("en-tete : %s", ligne) ; //affiche ligne par ligne
    do {
        if( fgets(ligne, 100, annuaire))
            printf("%s",ligne) ;
    } while ( ! feof(annuaire)) ;
    return EXIT_SUCCESS;
}
