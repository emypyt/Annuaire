#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fonctions.h"
#define chemin "annuaire_exemple.csv"
#define taille_tab 5001

int main(){
    CLIENT tab[taille_tab];
    FILE * annuaire = fopen(chemin, "a+"); //on doit mettre r+ et pas w+ car d'apres le cours, si le fichier existe son contenu est efface, sinon il est cree
    if (annuaire == NULL ){
        printf("Echec ouverture fichier \n");
        perror("fopen");
        exit(EXIT_FAILURE);
    }
    //extrait_donnees(annuaire, tab);
    // printf("%s", tab[16].date_naissance);

//    int ind = 0;
//    char carac;
//    carac = fgetc(annuaire);
//    while(carac != '\n'){
//            ind++;
//            carac = fgetc(annuaire);
//    }
//    rewind()

    /*test ajout_client
    ajout_client(annuaire,tab);
    printf("%s",tab[5000].prenom);
    */
    /* test affichage nom_prenom_tel_mail
    affichage_nom_prenom_tel_mail(annuaire,tab);
    */
    char filtre[20];
    printf("Choisissez votre filtre entre le nom, le prenom, la profession, le code postal et l'age : ");
    fgets(filtre,20,stdin);
    //retrait_retour_ligne(filtre);
    if (strcmp(filtre,"nom")==0){
        printf("test reussi");
    }
    fclose(annuaire);
    return EXIT_SUCCESS;
}
