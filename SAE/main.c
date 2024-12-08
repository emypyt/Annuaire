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

    /*
    fgets(ligne, 100, annuaire) ;
    printf("en-tete : %s", ligne) ; //affiche ligne par ligne
    do {
        if( fgets(ligne, 100, annuaire))
            printf("%s",ligne) ;
    } while ( ! feof(annuaire)) ;*/

    //les deux fonctions fonctionnent quand elles sont executees independamment mais pas ensemble
    CLIENT tab[5000];
    /*
    int i=0;
    do{
        extrait_prenom(annuaire, tab[i].prenom);
        extrait_nom(annuaire, tab[i].nom);
        printf("prenom : %s\n", tab[i].prenom);
        printf("nom : %s\n", tab[i].nom);
        i++;
    } while(! feof(annuaire));*/
    int j = 0;
    int i = 0;
    char carac = fgetc(annuaire);
    while (carac != EOF){
        char ville_cp[50] = ""; //on met une chaine vide sinon elle ne se réinitialise pas au tour d'apres
        while(carac != ','){
            tab[j].prenom[i] = carac;
            i++;
            carac = fgetc(annuaire);
       }
        i=0;
        carac = fgetc(annuaire);
        while(carac != ','){
            tab[j].nom[i] = carac;
            i++;
            carac = fgetc(annuaire);

        }
        i = 0;
        carac = fgetc(annuaire);
        while(carac != ','){
            ville_cp[i] = carac;
            i++;
            carac = fgetc(annuaire);

        }
//        i = 0;
//        carac = fgetc(annuaire);
//        while(carac != ','){
//            tab[j].cp[i] = carac;
//            i++;
//            carac = fgetc(annuaire);
//
//        }
        i = 0;
        carac = fgetc(annuaire);
        while(carac != ','){
            tab[j].telephone[i] = carac;
            i++;
            carac = fgetc(annuaire);

        }
        i = 0;
        carac = fgetc(annuaire);
        while(carac != ','){
            tab[j].adresse_mel[i] = carac;
            i++;
            carac = fgetc(annuaire);

        }
        i = 0;
        carac = fgetc(annuaire);
        while(carac != ','){
            tab[j].profession[i] = carac;
            i++;
            carac = fgetc(annuaire);

        }
        i = 0;
        carac = fgetc(annuaire);
        while(carac != '\n'){
            tab[j].date_naissance[i] = carac;
            i++;
            carac = fgetc(annuaire);

        }
        if(strlen(ville_cp) > 0){
            int ind_var = 0;
            int ind_struct = 0;
            while(ville_cp[ind_var] != ' '){
                tab[j].ville[ind_struct] = ville_cp[ind_var];
                ind_var++;
                ind_struct++;
            }
            ind_struct = 0;
            ind_var++; //on exclut l'espace
            while(ville_cp[ind_var] != '\0'){
                tab[j].cp[ind_struct] = ville_cp[ind_var];
                ind_var++;
                ind_struct++;
            }
        }
        i = 0;
        carac = fgetc(annuaire);

        printf("prenom : %s\n", tab[j].prenom);
        printf("nom : %s\n", tab[j].nom);
        printf("ville : %s\n", tab[j].ville);
        printf("cp : %s\n", tab[j].cp);
        printf("telephone : %s\n", tab[j].telephone);
        printf("adresse mel : %s\n", tab[j].adresse_mel);
        printf("profession : %s\n", tab[j].profession);
        printf("date naissance : %s\n", tab[j].date_naissance);
        printf("\n");
        j++;
    }



    fclose(annuaire);

    return EXIT_SUCCESS;
}
