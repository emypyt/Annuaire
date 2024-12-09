#include <stdio.h>
#include <stdlib.h>
#include "fonctions.h"
#define chemin "annuaire_exemple.csv"

int main(){
    //CLIENT tab[5001];
    FILE * annuaire = fopen(chemin, "a+"); //on doit mettre r+ et pas w+ car d'apres le cours, si le fichier existe son contenu est efface, sinon il est cree
    if (annuaire == NULL ){
        printf("Echec ouverture fichier \n");
        perror("fopen");
        exit(EXIT_FAILURE);
    }
    //fprintf(annuaire, "text");
    // extrait_donnees(annuaire, tab);
    // printf("%s", tab[16].date_naissance);

    int ind = 0;
    char carac;
    carac = fgetc(annuaire);
    while(carac != '\n'){
            ind++;
            carac = fgetc(annuaire);
    }

    printf("Entrez un prenom : ");
    char nv_prenom[50];
    //scanf("%s", &nv_prenom);
    fgets(nv_prenom, 50, stdin);
    //tab[ind].prenom = nv_prenom;

    printf("Entrez un nom : ");
    char nv_nom[50];
    //scanf("%s", &nv_nom);
    fgets(nv_nom, 50, stdin);
    //tab[ind].nom = nv_nom;

    printf("Entrez une ville : ");
    char nv_ville[50];
    //scanf("%s", &nv_ville);
    fgets(nv_ville, 50, stdin);
    //tab[ind].ville = nv_ville;

    printf("Entrez un code postal : ");
    char nv_cp[50];
    //scanf("%s", &nv_cp);
    fgets(nv_cp, 50, stdin);
    //tab[ind].cp = nv_cp;

    printf("Entrez un numero de telephone : ");
    char nv_tel[50];
    //scanf("%s", &nv_tel);
    fgets(nv_tel, 50, stdin);
    //tab[ind].telephone = nv_tel;

    printf("Entrez une adresse mail : ");
    char nv_mail[50];
    //scanf("%s", &nv_mail);
    fgets(nv_mail, 50, stdin);
    //tab[ind].adresse_mel = nv_mail;

    printf("Entrez une profession : ");
    char nv_profession[50];
    //scanf("%s", &nv_profession);
    fgets(nv_profession, 50, stdin);
    //tab[ind].profession = nv_profession;

    printf("Entrez une date de naissance : ");
    char nv_naissance[50];
    //scanf("%s", &nv_naissance);
    fgets(nv_naissance, 50, stdin);
    //tab[ind].date_naissance = nv_naissance;

    fprintf(annuaire, "%s,%s,%s %s,%s,%s,%s,%s", nv_prenom, nv_nom, nv_ville, nv_cp, nv_tel, nv_mail, nv_profession, nv_naissance);

    fclose(annuaire);
    return EXIT_SUCCESS;
}
