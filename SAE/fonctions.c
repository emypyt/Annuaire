#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fonctions.h"

#define chemin "annuaire_exemple.csv"
#define taille_tab 5100


void extrait_donnees(FILE* annuaire, CLIENT tab[taille_tab]){ //emy
    int j = 0;
    int i = 0;
    char carac = fgetc(annuaire);
    while (carac != EOF){
        char ville_cp[50] = ""; //on met une chaine vide sinon elle ne se reinitialise pas au tour d'apres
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
        while(carac != ','){ //on cree une variable qui contiendra la ville et le code postal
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
        //on separe la ville du code postal (grace au separateur qui est l'espace) de la variable temporaire qu'on a cree avant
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
        j++;
    }
    int jour,mois,annee;
    printf("Saisissez la date du jour au format JJ/MM/AAAA : \n");
    scanf("%d/%d/%d", &jour, &mois, &annee);

    for(int k = 0; k<taille_tab; k++){
        age_client(tab, jour, mois, annee);
    }
}

void age_client(CLIENT tab[taille_tab], int j, int m, int a){//emy et selena
    for(int i=0;i<taille_tab;i++){
        int jour, mois, annee,age;
        sscanf(tab[i].date_naissance, "%d/%d/%d", &jour, &mois, &annee);
        if (tab[i].date_naissance[0] == '\0'){
            age=0;
        }
        else if (j>=jour && m>=mois){
            age=a-annee;
        }
        else{
            age = a-1-annee;
        }
        tab[i].age=age;
    }
}

int nombre_lignes(CLIENT tab[taille_tab]){
    int nb_lignes=0;
    int i=0;
    while (strlen(tab[i].telephone)!=0){
        i++;
        nb_lignes++;
    }
    return nb_lignes;
}

void retrait_retour_ligne(char* chaine){
    int taille = strlen(chaine);
    if(taille > 0 && chaine[taille-1] == '\n'){
        chaine[taille - 1] = '\0'; // on supprime le \n
    }
}

void ajout_retour_ligne(char* chaine){
    int taille = strlen(chaine);
    if(taille > 0 && chaine[taille-1] != '\n'){
        chaine[taille - 1] = '\n'; // on ajoute le \n
    }
}

void ajout_client(FILE* annuaire, int ligne, CLIENT tab[taille_tab]){ //emy et selena
    printf("Vous avez choisi d'enregistrer un nouveau client, saisissez un champ puis appuyez sur la touche Entree afin de passer au champ d'apres. \nEntrez un prenom (facultatif) : ");
    char nv_prenom[50];
    fflush(stdin); //il faut vider le tampon d'ecriture
    fgets(nv_prenom, 50, stdin);
    retrait_retour_ligne(nv_prenom); // pour eviter d'avoir un retour a la ligne
    strcpy(tab[ligne].prenom,nv_prenom);

    printf("Entrez un nom (facultatif) : ");
    char nv_nom[50];
    fgets(nv_nom, 50, stdin);
    retrait_retour_ligne(nv_nom);
    strcpy(tab[ligne].nom,nv_nom);

    printf("Entrez une ville (facultatif) : ");
    char nv_ville[50];
    fgets(nv_ville, 50, stdin);
    retrait_retour_ligne(nv_ville);
    strcpy(tab[ligne].ville,nv_ville);

    printf("Entrez un code postal (facultatif) : ");
    char nv_cp[50];
    fgets(nv_cp, 50, stdin);
    retrait_retour_ligne(nv_cp);
    strcpy(tab[ligne].cp,nv_cp);

    char nv_tel[50];
    int num_valide;
    do{
        num_valide=1;
        printf("Entrez un numero de telephone (points compris, obligatoire) : ");
        fgets(nv_tel, 50, stdin);
        retrait_retour_ligne(nv_tel);
        for (int j=0;j<ligne;j++){
            if(strcmp(tab[j].telephone,nv_tel)==0){
                num_valide=0;
                printf("Ce numero est deja enregistre.");
            }
        }
    }while(num_valide!=1);
    strcpy(tab[ligne].telephone,nv_tel);

    printf("Entrez une adresse mail (facultatif) : ");
    char nv_mail[50];
    fgets(nv_mail, 50, stdin);
    retrait_retour_ligne(nv_mail);
    strcpy(tab[ligne].adresse_mel,nv_mail);

    printf("Entrez une profession (facultatif) : ");
    char nv_profession[50];
    fgets(nv_profession, 50, stdin);
    retrait_retour_ligne(nv_profession);
    strcpy(tab[ligne].profession,nv_profession);

    printf("Entrez une date de naissance au format JJ/MM/AAAA (facultatif) : ");
    char nv_naissance[50];
    fgets(nv_naissance, 50, stdin);
    retrait_retour_ligne(nv_naissance);

    strcpy(tab[ligne].date_naissance,nv_naissance);
    ajout_retour_ligne(nv_naissance);

    fprintf(annuaire, "%s,%s,%s %s,%s,%s,%s,%s", nv_prenom, nv_nom, nv_ville, nv_cp, nv_tel, nv_mail, nv_profession, nv_naissance);
}

void suppression_client(FILE* annuaire, int ligne, CLIENT tab[taille_tab]){ //emy
    int nb_clients = ligne;
    int trouve = 0;
    char tel_recherche[50];
    printf("Saisir le numero de telephone du client, points compris : ");
    fflush(stdin);
    fgets(tel_recherche, 50, stdin);
    retrait_retour_ligne(tel_recherche);
    for(int i = 0; i < nb_clients; i++){
        if(strcmp(tab[i].telephone, tel_recherche) == 0){
            trouve = 1;
            for(int j = i; j < nb_clients; j++){ //on decale tous les suivants pour supprimer le client
                tab[j] = tab[j + 1];
            }
            nb_clients--; //car on a supprime un client
            sauvegarde(annuaire, ligne-1, tab); //modifie aussi dans l'annuaire
        }
    }
    if(trouve == 1){
        printf("Client supprime avec succes.\n");
    }
    else{
        printf("La suppression a echoue car le client n'existe pas.\n");
    }
}

void affichage_client(FILE* annuaire,int ligne, CLIENT tab[taille_tab]){ //emy
    int numero;
    printf("Vous avez choisi d'afficher la liste des donnees de tous les clients.\n");
    printf("0. Pas de tri\n");
    // les clients pour lesquels le champ n'est pas renseigne sont places en tete de liste
    printf("1. Tri sur le nom, dans l'ordre alphabetique\n");
    printf("2. Tri sur le code postal, dans l'ordre croissant\n");
    printf("3. Tri sur la profession, dans l'ordre alphabetique\n");
    printf("4. Tri sur la date de naissance, du plus jeune au plus age\n");
    printf("Saisissez le numero correspondant au tri : ");
    scanf("%d", &numero);

    if(numero == 0 || numero == 1 || numero == 2 || numero == 3 || numero == 4){ // si le numero correspond a un tri
        if(numero == 1){
            printf("Les clients n'ayant pas de nom de famille sont affiches en premier.");
            tri_selection_nom(ligne, tab);
        }
        else if(numero == 2){
            printf("Les clients n'ayant pas de code postal sont affiches en premier.");
            tri_selection_cp(ligne, tab);
        }
        else if(numero == 3){
            printf("Les clients n'ayant pas de profession sont affiches en premier.");
            tri_selection_profession(ligne, tab);
        }
        else if(numero == 4){
            printf("Les clients n'ayant pas de date de naissance sont affiches en dernier.");
            tri_selection_naissance(ligne, tab);
        }
        for(int i = 0; i<ligne; i++){
            printf("client numero %d :\n", i+1);
            printf("prenom : %s\n", tab[i].prenom);
            printf("nom : %s\n", tab[i].nom);
            printf("ville : %s\n", tab[i].ville);
            printf("cp : %s\n", tab[i].cp);
            printf("telephone : %s\n", tab[i].telephone);
            printf("adresse mel : %s\n", tab[i].adresse_mel);
            printf("profession : %s\n", tab[i].profession);
            printf("age : %d\n",tab[i].age);
            printf("\n");
        }
    }
    else{ // si le numero ne correspond a aucun tri
        printf("Cette option n'existe pas.");
    }

}

void tri_selection_nom(int ligne, CLIENT tab[taille_tab]){ //emy
    int deb = 0, fin = ligne - 1, ind;
    char pp[50];
    CLIENT temp;

    while(deb < fin){
        strcpy(pp, tab[deb].nom);
        ind = deb;
        for(int i = deb; i <= fin; i++){
            if(stricmp(tab[i].nom, pp) < 0){
                strcpy(pp, tab[i].nom);
                ind = i;
            }
        }

        temp = tab[deb];//on echange tout le client et pas juste son nom
        tab[deb] = tab[ind];
        tab[ind] = temp;
        deb++;
    }
}

void tri_selection_cp(int ligne, CLIENT tab[taille_tab]){ //emy
    int deb = 0, fin = ligne - 1, ind;
    char pp[50];
    CLIENT temp;

    while(deb < fin){
        strcpy(pp, tab[deb].cp);
        ind = deb;
        for(int i = deb; i <= fin; i++){
            if(stricmp(tab[i].cp, pp) < 0){
                strcpy(pp, tab[i].cp);
                ind = i;
            }
        }

        temp = tab[deb];
        tab[deb] = tab[ind];
        tab[ind] = temp;
        deb++;
    }
}

void tri_selection_profession(int ligne, CLIENT tab[taille_tab]){ //emy
    int deb = 0, fin = ligne - 1, ind;
    char pp[50];
    CLIENT temp;

    while(deb < fin){
        strcpy(pp, tab[deb].profession);
        ind = deb;
        for(int i = deb; i <= fin; i++){
            if(stricmp(tab[i].profession, pp) < 0){
                strcpy(pp, tab[i].profession);
                ind = i;
            }
        }

        temp = tab[deb];
        tab[deb] = tab[ind];
        tab[ind] = temp;
        deb++;
    }
}

void tri_selection_naissance(int ligne, CLIENT tab[taille_tab]){ //emy
    int deb = 0, fin = ligne - 1, ind, pg, date; //la date la plus grande correspond a la personne la plus petite
    CLIENT temp;

    while(deb < fin){
        pg = convertir_date(tab[deb].date_naissance);
        ind = deb;
        for(int i = deb; i <= fin; i++){
            date = convertir_date(tab[i].date_naissance);
            if(date > pg){
                pg = date;
                ind = i;
            }
        }

        temp = tab[deb];
        tab[deb] = tab[ind];
        tab[ind] = temp;
        deb++;
    }
}

int convertir_date(char* date){
    if(date[0] != '\0'){
        int j, m, a;
        sscanf(date, "%d/%d/%d", &j, &m, &a); //sscanf marche comme fscanf mais dans une chaine de caracteres (d'ou le s)
        return a * 10000 + m * 100 + j;
    }
    else{
        return -1;
    }
}


void affichage_nom_prenom_tel_mail(FILE* annuaire, int ligne, CLIENT tab[taille_tab]){ //selena
    char nom[50],prenom[50],tel[50],mail[50];
    fflush(stdin);
    printf("Entrez le numero de telephone (points compris) d'un client : ");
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

    for(int i=0;i<ligne;i++){
        if(strcmp(tel,tab[i].telephone)==0 && (stricmp(prenom,"")==0 || stricmp(prenom,tab[i].prenom)==0) && (stricmp(nom,"")==0 || stricmp(nom,tab[i].nom)==0)&& (stricmp(mail,"")==0 || stricmp(mail,tab[i].adresse_mel)==0)){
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
        else if(stricmp(tel,tab[i].telephone)==0 && (stricmp(prenom,tab[i].prenom)!=0 || stricmp(nom,tab[i].nom)!=0 || stricmp(mail,tab[i].adresse_mel)!=0)){
            printf("Les informations saisies ne correspondent pas a une personne.");
        }
    }
}

void filtre(FILE* annuaire, int ligne, CLIENT tab[taille_tab]){ //selena
    char filtre[20],critere[50];
    fflush(stdin);
    printf("Choisissez votre filtre entre le nom, le prenom, la profession, le code postal et l'age : ");
    fgets(filtre,20,stdin);
    retrait_retour_ligne(filtre);
    printf("Entrez le critere : ");
    fgets(critere,50,stdin);
    retrait_retour_ligne(critere);
    if (stricmp(filtre,"nom")==0){
        int pos;
        printf("A quelle position dans le filtre votre motif commence-t-il ? ");
        scanf("%d",&pos);
        filtre_nom(ligne,tab,critere,pos);
    }
    else if (stricmp(filtre,"prenom")==0){
        int pos;
        printf("A quelle position dans le filtre votre motif commence-t-il ? ");
        scanf("%d",&pos);
        filtre_prenom(ligne,tab,critere,pos);
    }
    else if (stricmp(filtre,"profession")==0){
        int pos;
        printf("A quelle position dans le filtre votre motif commence-t-il ? ");
        scanf("%d",&pos);
        filtre_profession(ligne,tab,critere,pos);
    }
    else if (stricmp(filtre,"code postal")==0){
        int pos;
        printf("A quelle position dans le filtre votre motif commence-t-il ? ");
        scanf("%d",&pos);
        filtre_cp(ligne,tab,critere,pos);
    }
    else if (stricmp(filtre,"age")==0){
        filtre_age(ligne,tab,critere);
    }
}

void filtre_nom(int ligne, CLIENT tab[taille_tab],char critere[50],int position){ //selena
    for(int i=0;i<ligne;i++){
        int j=position-1;
        int ind_critere=0;
        int validation=1;
        char carac_critere[2]={critere[ind_critere]};
        char carac_nom[2]={tab[i].nom[j]};
        while(carac_critere[0]!='\0'&&carac_nom[0]!='\0'&&validation==1){
            if(stricmp(carac_critere,carac_nom)!=0){
                validation=0;
            }
            j++;
            ind_critere++;
            carac_critere[0]=critere[ind_critere];
            carac_nom[0]=tab[i].nom[j];
        }
        if (strlen(tab[i].nom)==0){
            validation=0;
        }
        if (validation==1){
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

void filtre_prenom(int ligne, CLIENT tab[taille_tab],char critere[50],int position){ //selena
    for(int i=0;i<ligne;i++){
        int j=position-1;
        int ind_critere=0;
        int validation=1;
        char carac_critere[2]={critere[ind_critere]};
        char carac_prenom[2]={tab[i].prenom[j]};
        while(carac_critere[0]!='\0' && carac_prenom[0]!='\0' && validation==1){
            if(stricmp(carac_critere,carac_prenom)!=0){
                validation=0;
            }
            j++;
            ind_critere++;
            carac_critere[0]=critere[ind_critere];
            carac_prenom[0]=tab[i].prenom[j];
        }
        if (strlen(tab[i].prenom)==0){
            validation=0;
        }
        if (validation==1){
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

void filtre_profession(int ligne, CLIENT tab[taille_tab],char critere[50],int position){ //selena
    for(int i=0;i<ligne;i++){
        int j=position-1;
        int ind_critere=0;
        int validation=1;
        char carac_critere[2]={critere[ind_critere]};
        char carac_profession[2]={tab[i].profession[j]};
        while(carac_critere[0]!='\0'&&carac_profession[0]!='\0'&&validation==1){
            if(stricmp(carac_critere,carac_profession)!=0){
                validation=0;
            }
            j++;
            ind_critere++;
            carac_critere[0]=critere[ind_critere];
            carac_profession[0]=tab[i].profession[j];
        }
        if (strlen(tab[i].profession)==0){
            validation=0;
        }
        if (validation==1){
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

void filtre_cp(int ligne, CLIENT tab[taille_tab],char critere[50],int position){ //selena
    for(int i=0;i<ligne;i++){
        int j=position-1;
        int ind_critere=0;
        int validation=1;
        char carac_critere[2]={critere[ind_critere]};
        char carac_cp[2]={tab[i].cp[j]};
        while(carac_critere[0]!='\0'&&carac_cp[0]!='\0'&&validation==1){
            if(stricmp(carac_critere,carac_cp)!=0){
                validation=0;
            }
            j++;
            ind_critere++;
            carac_critere[0]=critere[ind_critere];
            carac_cp[0]=tab[i].cp[j];
        }
        if (strlen(tab[i].cp)==0){
            validation=0;
        }
        if (validation==1){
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

void filtre_age(int ligne, CLIENT tab[taille_tab],char critere[50]){ //selena
    int critere_age;
    sscanf(critere,"%d",&critere_age);
    for(int i=0;i<taille_tab;i++){
        int validation=1;
        if(critere_age!=tab[i].age){
            validation=0;
        }
        if (validation==1){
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


void affiche_manquants(FILE* annuaire, int ligne, CLIENT tab[taille_tab]){ //emy
    int compteur = 0;
    for(int i = 0; i<ligne; i++){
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

    printf("nombre de clients pour lesquels les donnees sont manquantes : %d\n", compteur);
}

void sauvegarde(FILE* annuaire,int ligne_fin,CLIENT tab[taille_tab]){//selena
    FILE * annuaire_sauvegarde = fopen("annuaire_sauvegarde.csv", "a+");//creation d'un annuaire temporaire
    if (annuaire_sauvegarde == NULL ){
        printf("Echec creation fichier \n");
        perror("fopen");
        exit(EXIT_FAILURE);
    }
    for (int i=0;i<ligne_fin;i++){//ecrit toutes les modifications du tableau dans l'annuaire temporaire
        if(strcmp(tab[i].ville,"")==0||strcmp(tab[i].cp,"")==0){
            fprintf(annuaire_sauvegarde,"%s,%s,%s%s,%s,%s,%s,%s\n",tab[i].prenom,tab[i].nom,tab[i].ville,tab[i].cp,tab[i].telephone,tab[i].adresse_mel,tab[i].profession,tab[i].date_naissance);
        }
        else{
            fprintf(annuaire_sauvegarde,"%s,%s,%s %s,%s,%s,%s,%s\n",tab[i].prenom,tab[i].nom,tab[i].ville,tab[i].cp,tab[i].telephone,tab[i].adresse_mel,tab[i].profession,tab[i].date_naissance);
        }
    }
    fclose(annuaire);
    fclose(annuaire_sauvegarde);
    remove("annuaire_exemple.csv");//supprime l'annuaire de depart
    rename("annuaire_sauvegarde.csv","annuaire_exemple.csv");//renomme l'annuaire avec les modifications sous le nom de l'annuaire de depart
    fopen(chemin,"a+");//re-ouverture du nouvel annuaire pour pouvoir enchainer les fonctions
}

void modification_client(FILE* annuaire, int ligne, CLIENT tab[taille_tab]){ //selena
    char tel_a_rechercher[50];
    fflush(stdin);
    printf("Entrez le numero de telephone (points compris) du client a modifier : ");
    fgets(tel_a_rechercher,50,stdin);
    retrait_retour_ligne(tel_a_rechercher);
    int i=0;
    while(strcmp(tel_a_rechercher,tab[i].telephone)!=0&&i<ligne){
        i++;
    }
    if(strcmp(tel_a_rechercher,tab[i].telephone)==0){
        printf("Voici le client que vous voulez modifier :\n");
        printf("prenom : %s\n", tab[i].prenom);
        printf("nom : %s\n", tab[i].nom);
        printf("ville : %s\n", tab[i].ville);
        printf("cp : %s\n", tab[i].cp);
        printf("telephone : %s\n", tab[i].telephone);
        printf("adresse mel : %s\n", tab[i].adresse_mel);
        printf("profession : %s\n", tab[i].profession);
        printf("date naissance : %s\n", tab[i].date_naissance);
        printf("\nSaisissez un champ puis appuyez sur la touche Entree afin de passer au champ d'apres. \nEntrez un prenom : ");
        char nv_prenom[50];
        fgets(nv_prenom, 50, stdin);
        retrait_retour_ligne(nv_prenom);
        strcpy(tab[i].prenom,nv_prenom);

        printf("Entrez un nom : ");
        char nv_nom[50];
        fgets(nv_nom, 50, stdin);
        retrait_retour_ligne(nv_nom);
        strcpy(tab[i].nom,nv_nom);

        printf("Entrez une ville : ");
        char nv_ville[50];
        fgets(nv_ville, 50, stdin);
        retrait_retour_ligne(nv_ville);
        strcpy(tab[i].ville,nv_ville);

        printf("Entrez un code postal : ");
        char nv_cp[50];
        fgets(nv_cp, 50, stdin);
        retrait_retour_ligne(nv_cp);
        strcpy(tab[i].cp,nv_cp);

        char nv_tel[50];
        int num_valide;
        do{
            num_valide=1;
            printf("Entrez un numero de telephone (points compris) : ");
            fgets(nv_tel, 50, stdin);
            retrait_retour_ligne(nv_tel);
            for (int j=0;j<ligne;j++){
                if(j!=i&&strcmp(tab[j].telephone,nv_tel)==0){
                    num_valide=0;
                }
            }
        }while(num_valide!=1);
        strcpy(tab[i].telephone,nv_tel);

        printf("Entrez une adresse mail : ");
        char nv_mail[50];
        fgets(nv_mail, 50, stdin);
        retrait_retour_ligne(nv_mail);
        strcpy(tab[i].adresse_mel,nv_mail);

        printf("Entrez une profession : ");
        char nv_profession[50];
        fgets(nv_profession, 50, stdin);
        retrait_retour_ligne(nv_profession);
        strcpy(tab[i].profession,nv_profession);

        printf("Entrez une date de naissance : ");
        char nv_naissance[50];
        fgets(nv_naissance, 50, stdin);
        retrait_retour_ligne(nv_naissance);

        strcpy(tab[i].date_naissance,nv_naissance);
        ajout_retour_ligne(nv_naissance);

        printf("Voici le client modifie  :\n");
        printf("prenom : %s\n", tab[i].prenom);
        printf("nom : %s\n", tab[i].nom);
        printf("ville : %s\n", tab[i].ville);
        printf("cp : %s\n", tab[i].cp);
        printf("telephone : %s\n", tab[i].telephone);
        printf("adresse mel : %s\n", tab[i].adresse_mel);
        printf("profession : %s\n", tab[i].profession);
        printf("date naissance : %s\n", tab[i].date_naissance);
        sauvegarde(annuaire,taille_tab, tab);//modifie aussi dans l'annuaire
    }
}

