#include <stdio.h>
#include <string.h>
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

void extrait_donnees(FILE* annuaire, CLIENT tab[5000]){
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

void ajout_client(FILE* annuaire){
    int ind = 0;
    char carac;
    carac = fgetc(annuaire);
    while(carac != '\n'){
            ind++;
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
}

void retrait_retour_ligne(char* chaine){ //pq on met char* et pas juste char?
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
