#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fonctions.h"
#define chemin "annuaire_exemple.csv"
#define taille_tab 5001


void extrait_donnees(FILE* annuaire, CLIENT tab[taille_tab]){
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
        tab[j].prenom[i] = '\0';
        i=0;
        carac = fgetc(annuaire);
        while(carac != ','){
            tab[j].nom[i] = carac;
            i++;
            carac = fgetc(annuaire);
        }
        tab[j].nom[i] = '\0';
        i = 0;
        carac = fgetc(annuaire);
        while(carac != ','){
            ville_cp[i] = carac;
            i++;
            carac = fgetc(annuaire);
        }
        ville_cp[i] = '\0';
        i = 0;
        carac = fgetc(annuaire);
        while(carac != ','){
            tab[j].telephone[i] = carac;
            i++;
            carac = fgetc(annuaire);
        }
        tab[j].telephone[i] = '\0';
        i = 0;
        carac = fgetc(annuaire);
        while(carac != ','){
            tab[j].adresse_mel[i] = carac;
            i++;
            carac = fgetc(annuaire);
        }
        tab[j].adresse_mel[i] = '\0';
        i = 0;
        carac = fgetc(annuaire);
        while(carac != ','){
            tab[j].profession[i] = carac;
            i++;
            carac = fgetc(annuaire);
        }
        tab[j].profession[i] = '\0';
        i = 0;
        carac = fgetc(annuaire);
        while(carac != '\n'){
            tab[j].date_naissance[i] = carac;
            i++;
            carac = fgetc(annuaire);
        }
        tab[j].date_naissance[i] = '\0';
        if(strlen(ville_cp) > 0){
            int ind_var = 0; //indice de ville_cp
            int ind_struct = 0; //indice de ville
            while(ville_cp[ind_var] != '\0' && !(ville_cp[ind_var] == ' ' && (ville_cp[ind_var + 1] >= 48 && ville_cp[ind_var + 1] <= 57))){ // si ce n'est pas un espace et que le caractere d'apres n'est pas un chiffre
                tab[j].ville[ind_struct] = ville_cp[ind_var];
                ind_var++;
                ind_struct++;
            }
            tab[j].ville[ind_struct] = '\0';

            if(ville_cp[ind_var] == ' ' && ville_cp[ind_var + 1] >= 48 && ville_cp[ind_var + 1] <= 57){
                ind_struct = 0;
                ind_var++; //on exclut l'espace
                while(ville_cp[ind_var] != '\0'){
                    tab[j].cp[ind_struct] = ville_cp[ind_var];
                    ind_var++;
                    ind_struct++;
                }
                tab[j].cp[ind_struct] = '\0';
            }
            else{
                tab[j].cp[0] = '\0';
            }

        }
        i = 0;
        carac = fgetc(annuaire);
        //  && (ville_cp[ind_var+1]<48 && ville_cp[ind_var+1]>57)
        // Je fais des tests, la mise en commentaire est temporaire

        printf("%d", j);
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
}

void retrait_retour_ligne(char* chaine){ //pq on met char* et pas juste char? Pour sélectionner le premier caractere de char qui designe la chaine
    int taille = strlen(chaine);
    if(taille > 0 && chaine[taille-1] == '\n'){ // on met taille>0 pour éviter les pb si la chaine est vide (car on ne peut pas accéder à chaine[-1]
        chaine[taille - 1] = '\0'; // on supprime le \n
    }
}

void ajout_retour_ligne(char* chaine){ //pq on met char* et pas juste char?
    int taille = strlen(chaine);
    if(taille > 0 && chaine[taille-1] != '\n'){
        chaine[taille - 1] = '\n'; // on ajoute le \n
    }
}

void ajout_client(FILE* annuaire,CLIENT tab[taille_tab]){
    printf("Vous avez choisi d'enregistrer un nouveau client, saisissez un champ puis appuyez sur la touche Entree afin de passer au champ d'apres. \nEntrez un prenom : ");
    char nv_prenom[50];
    fgets(nv_prenom, 50, stdin); // on utilise fgets et pas scanf car scanf gere mal les espaces
    retrait_retour_ligne(nv_prenom);
    strcpy(tab[5000].prenom,nv_prenom);

    printf("Entrez un nom : ");
    char nv_nom[50];
    fgets(nv_nom, 50, stdin);
    retrait_retour_ligne(nv_nom);
    strcpy(tab[5000].nom,nv_nom);

    printf("Entrez une ville : ");
    char nv_ville[50];
    fgets(nv_ville, 50, stdin);
    retrait_retour_ligne(nv_ville);
    strcpy(tab[5000].ville,nv_ville);

    printf("Entrez un code postal : ");
    char nv_cp[50];
    fgets(nv_cp, 50, stdin);
    retrait_retour_ligne(nv_cp);
    strcpy(tab[5000].cp,nv_cp);

    printf("Entrez un numero de telephone : ");
    char nv_tel[50];
    fgets(nv_tel, 50, stdin);
    retrait_retour_ligne(nv_tel);
    strcpy(tab[5000].telephone,nv_tel);

    printf("Entrez une adresse mail : ");
    char nv_mail[50];
    fgets(nv_mail, 50, stdin);
    retrait_retour_ligne(nv_mail);
    strcpy(tab[5000].adresse_mel,nv_mail);

    printf("Entrez une profession : ");
    char nv_profession[50];
    fgets(nv_profession, 50, stdin);
    retrait_retour_ligne(nv_profession);
    strcpy(tab[5000].profession,nv_profession);

    printf("Entrez une date de naissance : ");
    char nv_naissance[50];
    fgets(nv_naissance, 50, stdin);
    retrait_retour_ligne(nv_naissance);
    //on n'enleve pas le retour a la ligne ici car sinon ca ne revient pas a la ligne pour la saisie du client d'apres
    strcpy(tab[5000].date_naissance,nv_naissance);
    ajout_retour_ligne(nv_naissance);

    fprintf(annuaire, "%s,%s,%s %s,%s,%s,%s,%s", nv_prenom, nv_nom, nv_ville, nv_cp, nv_tel, nv_mail, nv_profession, nv_naissance);
}

void suppression_client(FILE* annuaire, CLIENT tab[taille_tab]){

}
void affichage_nom_prenom_tel_mail(FILE* annuaire,CLIENT tab[taille_tab]){
    char nom[50],prenom[50],tel[50],mail[50];
    extrait_donnees(annuaire,tab);

    printf("Entrez le numero de telephone d'un client : ");
    fgets(tel, 50, stdin);
    retrait_retour_ligne(tel);

    printf("Entrez le prenom d'un client si vous le souhaitez : ");
    fgets(prenom, 50, stdin);
    retrait_retour_ligne(prenom);

    printf("Entrez le nom d'un client si vous le souhaitez : ");
    fgets(nom, 50, stdin);
    retrait_retour_ligne(nom);

    printf("Entrez l'adresse mail d'un client si vous le souhaitez : ");
    fgets(mail, 50, stdin);
    retrait_retour_ligne(mail);

    for(int i=0;i<taille_tab;i++){
        if(strcmp(tel,tab[i].telephone)==0 && (strcmp(prenom,"")==0 || strcmp(prenom,tab[i].prenom)==0) && (strcmp(nom,"")==0 || strcmp(nom,tab[i].nom)==0)&& (strcmp(mail,"")==0 || strcmp(mail,tab[i].adresse_mel)==0)){
            printf("prenom : %s\n", tab[i].prenom);
            printf("nom : %s\n", tab[i].nom);
            printf("ville : %s\n", tab[i].ville);
            printf("cp : %s\n", tab[i].cp);
            printf("telephone : %s\n", tab[i].telephone);
            printf("adresse mel : %s\n", tab[i].adresse_mel);
            printf("profession : %s\n", tab[i].profession);
            printf("date naissance : %s\n", tab[i].date_naissance);
            printf("\n");
        }
        else if(strcmp(tel,tab[i].telephone)==0 && (strcmp(prenom,tab[i].prenom)!=0 || strcmp(nom,tab[i].nom)!=0 || strcmp(mail,tab[i].adresse_mel)!=0)){
            printf("Les informations saisies ne correspondent pas a une personne.");
        }
    }
}

// filtres
// est-ce que le critère est soit la première lettre du champ, soit le champ complet ou ça peut être un morceau ?
// si c'est un morceau (le + compliqué), parcourir le critère et regarder si la lettre est dans le tableau, utilisation de strchr
/*
char filtre[20],critere[50];
printf("Choisissez votre filtre entre le nom, le prenom, la profession, le code postal et l'age : ");
fgets(filtre,20,stdin);
retrait_retour_ligne(filtre);
if (strcmp(filtre,"nom")==0){
    printf("Entrez le critere : ");
    fgets(critere,50,stdin);
    retrait_retour_ligne(critere);
    for(int i=0;i<taille_tab;i++){
        if(strcmp(critere,tab[i].nom)==0){
            printf("prenom : %s\n", tab[i].prenom);
            printf("nom : %s\n", tab[i].nom);
            printf("ville : %s\n", tab[i].ville);
            printf("cp : %s\n", tab[i].cp);
            printf("telephone : %s\n", tab[i].telephone);
            printf("adresse mel : %s\n", tab[i].adresse_mel);
            printf("profession : %s\n", tab[i].profession);
            printf("date naissance : %s\n", tab[i].date_naissance);
            printf("\n");
        }
    }
}
*/

void affiche_manquants(FILE* annuaire, CLIENT tab[taille_tab]){ //affiche une personne bizarre à la fin
    extrait_donnees(annuaire, tab);
    int compteur = 0;
    for(int i = 0; i<taille_tab; i++){
        if (strlen(tab[i].prenom) == 0 || strlen(tab[i].nom) == 0 || strlen(tab[i].ville) == 0 ||
            strlen(tab[i].cp) == 0 || strlen(tab[i].telephone) == 0 || strlen(tab[i].adresse_mel) == 0 ||
            strlen(tab[i].profession) == 0 || strlen(tab[i].date_naissance) == 0) {

            compteur++;
            printf("prenom : %s\n", tab[i].prenom);
            printf("nom : %s\n", tab[i].nom);
            printf("ville : %s\n", tab[i].ville);
            printf("cp : %s\n", tab[i].cp);
            printf("telephone : %s\n", tab[i].telephone);
            printf("adresse mel : %s\n", tab[i].adresse_mel);
            printf("profession : %s\n", tab[i].profession);
            printf("date naissance : %s\n", tab[i].date_naissance);
            printf("\n");
        }
    }

    printf("nombre de clients pour lesquels les donnees sont manquantes : %d", compteur);
}
