#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fonctions.h"

#define chemin "annuaire_exemple.csv"
#define taille_tab 5000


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
        //  && (ville_cp[ind_var+1]<48 && ville_cp[ind_var+1]>57)
        // Je fais des tests, la mise en commentaire est temporaire

        /*
        printf("%d", j);
        printf("prenom : %s\n", tab[j].prenom);
        printf("nom : %s\n", tab[j].nom);
        printf("ville : %s\n", tab[j].ville);
        printf("cp : %s\n", tab[j].cp);
        printf("telephone : %s\n", tab[j].telephone);
        printf("adresse mel : %s\n", tab[j].adresse_mel);
        printf("profession : %s\n", tab[j].profession);
        printf("date naissance : %s\n", tab[j].date_naissance);
        printf("\n");*/

        j++;
    }
}

void retrait_retour_ligne(char* chaine){ //pq on met char* et pas juste char? Pour selectionner le premier caractere de char qui designe la chaine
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
    printf("Vous avez choisi d'enregistrer un nouveau client, saisissez un champ puis appuyez sur la touche Entree afin de passer au champ d'apres. \nEntrez un prenom (facultatif) : ");
    char nv_prenom[50];
    fflush(stdin); //il faut vider le tampon d'ecriture car ca met un \n a cause du scanf du menu
    fgets(nv_prenom, 50, stdin); // on utilise fgets et pas scanf car scanf gere mal les espaces
    retrait_retour_ligne(nv_prenom); // pour eviter d'avoir un retour a la ligne
    strcpy(tab[5000].prenom,nv_prenom);

    printf("Entrez un nom (facultatif) : ");
    char nv_nom[50];
    fgets(nv_nom, 50, stdin);
    retrait_retour_ligne(nv_nom);
    strcpy(tab[5000].nom,nv_nom); // mais si on met 5000 ca va pas aller si on ajoute 3 personnes par exemple

    printf("Entrez une ville : ");
    char nv_ville[50];
    fgets(nv_ville, 50, stdin);
    retrait_retour_ligne(nv_ville);
    strcpy(tab[5000].ville,nv_ville);

    printf("Entrez un code postal (facultatif) : ");
    char nv_cp[50];
    fgets(nv_cp, 50, stdin);
    retrait_retour_ligne(nv_cp);
    strcpy(tab[5000].cp,nv_cp);

    printf("Entrez un numero de telephone sans espaces/tirets (obligatoire) : ");
    char nv_tel[50];
    fgets(nv_tel, 50, stdin);
    retrait_retour_ligne(nv_tel);
    strcpy(tab[5000].telephone,nv_tel);

    printf("Entrez une adresse mail (facultatif) : ");
    char nv_mail[50];
    fgets(nv_mail, 50, stdin);
    retrait_retour_ligne(nv_mail);
    strcpy(tab[5000].adresse_mel,nv_mail);

    printf("Entrez une profession (facultatif) : ");
    char nv_profession[50];
    fgets(nv_profession, 50, stdin);
    retrait_retour_ligne(nv_profession);
    strcpy(tab[5000].profession,nv_profession);

    printf("Entrez une date de naissance au format JJ/MM/AAAA (facultatif) : ");
    char nv_naissance[50];
    fgets(nv_naissance, 50, stdin);
    retrait_retour_ligne(nv_naissance);
    //on n'enleve pas le retour a la ligne ici car sinon ca ne revient pas a la ligne pour la saisie du client d'apres
    strcpy(tab[5000].date_naissance,nv_naissance);
    ajout_retour_ligne(nv_naissance);

    fprintf(annuaire, "%s,%s,%s %s,%s,%s,%s,%s", nv_prenom, nv_nom, nv_ville, nv_cp, nv_tel, nv_mail, nv_profession, nv_naissance);
}

void suppression_client(FILE* annuaire, CLIENT tab[taille_tab]){
    int nb_clients = taille_tab; //je suis pas tres sure
    int trouve = 0;
    char tel_recherche[50];
    printf("Saisir le numero de telephone du client sans espaces/tirets : ");
    fflush(stdin); //il faut vider le tampon d'ecriture car ca met un \n a cause du scanf du menu
    fgets(tel_recherche, 50, stdin);
    retrait_retour_ligne(tel_recherche); //pour eviter que le saut de ligne rende la comparaison avec strcmp() fausse pour rien
    for(int i = 0; i < nb_clients; i++){
        if(strcmp(tab[i].telephone, tel_recherche) == 0){ //si les 2 chaines sont identiques, strcmp() renvoie 0
            trouve = 1;
            for(int j = i; j < nb_clients; j++){ //on decale tous les suivants pour supprimer le client
                tab[j] = tab[j + 1];
            }
            nb_clients--; //car on a supprime un client
            sauvegarde(annuaire, tab); //modifie aussi dans l'annuaire
        }
    }
    if(trouve == 1){
        printf("Client supprime avec succes.\n");
    }
    else{
        printf("La suppression a echoue car le client n'existe pas.\n");
    }
}

void affichage_client(FILE* annuaire, CLIENT tab[taille_tab]){
    //extrait_donnees(annuaire,tab);si tu es ok a la laisser dans le main on peut supprimer cette ligne
    int numero, jour, mois, annee;
    printf("Vous avez choisi d'afficher la liste des donnees de tous les clients.\n");
    printf("0. Pas de tri\n");
    // les clients pour lesquels le champ n'est pas renseigne sont places en tete de liste
    printf("1. Tri sur le nom, dans l'ordre alphabetique\n");
    printf("2. Tri sur le code postal, dans l'ordre croissant\n");
    printf("3. Tri sur la profession, dans l'ordre alphabetique\n");
    printf("4. Tri sur la date de naissance, du plus jeune au plus age\n");
    printf("Saisissez le numero correspondant au tri : ");
    scanf("%d", &numero);
    printf("Saisissez la date du jour au format JJ/MM/AAAA : \n"); //est ce qu'on laisse ca dans cette fonction ou on la met dans la fonction age_client() ?
    scanf("%d/%d/%d", &jour, &mois, &annee);
    if(numero == 0 || numero == 1 || numero == 2 || numero == 3 || numero == 4){ // si le numero correspond a un tri
        if(numero == 1){ // si c'est le tri 1
            printf("Les clients n'ayant pas de nom de famille sont affiches en premier.");
            tri_selection_nom(tab);
        }
        else if(numero == 2){ // si c'est le tri 2
            printf("Les clients n'ayant pas de code postal sont affiches en premier.");
            tri_selection_cp(tab);
        }
        else if(numero == 3){ //si c'est le tri 3
            printf("Les clients n'ayant pas de profession sont affiches en premier.");
            tri_selection_profession(tab);
        }
        else if(numero == 4){ //si c'est le tri 4
            printf("Les clients n'ayant pas de date de naissance sont affiches en dernier.");
            tri_selection_naissance(tab);
        }
        for(int i = 0; i<taille_tab; i++){
            printf("client numero %d :\n", i+1);
            printf("prenom : %s\n", tab[i].prenom);
            printf("nom : %s\n", tab[i].nom);
            printf("ville : %s\n", tab[i].ville);
            printf("cp : %s\n", tab[i].cp);
            printf("telephone : %s\n", tab[i].telephone);
            printf("adresse mel : %s\n", tab[i].adresse_mel);
            printf("profession : %s\n", tab[i].profession);
            //printf("date naissance : %s\n", tab[i].date_naissance); //il n'est pas indique qu'on doit afficher la date de naissance du client mais plutot son age
            printf("age : ");
            age_client(tab[i].date_naissance, jour, mois, annee);
            printf("\n");
        }
    }
    else{ // si le numero ne correspond a aucun tri
        printf("Cette option n'existe pas.");
    }

}

void tri_selection_nom(CLIENT tab[taille_tab]){ //tri sur une chaine de caractere
    int deb = 0, fin = taille_tab - 1, ind;
    char pp[50];
    CLIENT temp;

    while(deb < fin){
        strcpy(pp, tab[deb].nom); //le plus petit est le nom de la 1e personne et on le copie dans pp
        ind = deb;
        for(int i = deb; i <= fin; i++){
            if(stricmp(tab[i].nom, pp) < 0){ //on compare lexicalement les 2 donnees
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

void tri_selection_cp(CLIENT tab[taille_tab]){
    int deb = 0, fin = taille_tab - 1, ind;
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

void tri_selection_profession(CLIENT tab[taille_tab]){
    int deb = 0, fin = taille_tab - 1, ind;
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

void tri_selection_naissance(CLIENT tab[taille_tab]){
    int deb = 0, fin = taille_tab - 1, ind, pg, date; //la date la plus grande correspond a la personne la plus petite
    CLIENT temp;

    while(deb < fin){
        pg = convertir_date(tab[deb].date_naissance);
        ind = deb;
        for(int i = deb; i <= fin; i++){
            date = convertir_date(tab[i].date_naissance);
            if(date > pg){ //trie du plus jeune au plus age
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

void age_client(char* date, int jour, int mois, int annee){ //est ce qu'on precise le nb de jours et de mois? en général, seule l'année compte
    if(date[0] != '\0'){
        int jour_client, mois_client, annee_client;
        sscanf(date, "%d/%d/%d", &jour_client, &mois_client, &annee_client); //lecture de la date de naissance

        int annees_age = annee - annee_client;
        //int mois_age = mois - mois_client;
        //int jours_age = jour - jour_client;

        printf("%d ans\n", annees_age);
        //printf("%d an(s), %d mois et %d jour(s)\n", annees_age, mois_age, jours_age);
    }
    else{
        printf("0 an\n");
        //printf("0 an(s), 0 mois et 0 jour(s)\n");
    }
}

void affichage_nom_prenom_tel_mail(FILE* annuaire,CLIENT tab[taille_tab]){
    char nom[50],prenom[50],tel[50],mail[50];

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

void filtre(FILE* annuaire,CLIENT tab[taille_tab]){
    char filtre[20],critere[50];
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
        filtre_nom(tab,critere,pos);
    }
    else if (stricmp(filtre,"prenom")==0){
        int pos;
        printf("A quelle position dans le filtre votre motif commence-t-il ? ");
        scanf("%d",&pos);
        filtre_prenom(tab,critere,pos);
    }
    else if (stricmp(filtre,"profession")==0){
        int pos;
        printf("A quelle position dans le filtre votre motif commence-t-il ? ");
        scanf("%d",&pos);
        filtre_profession(tab,critere,pos);
    }
    else if (stricmp(filtre,"code postal")==0){
        int pos;
        printf("A quelle position dans le filtre votre motif commence-t-il ? ");
        scanf("%d",&pos);
        filtre_cp(tab,critere,pos);
    }
    else if (stricmp(filtre,"age")==0){
        filtre_age(tab,critere);
    }
}

void filtre_nom(CLIENT tab[taille_tab],char critere[50],int position){
    for(int i=0;i<taille_tab;i++){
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

void filtre_prenom(CLIENT tab[taille_tab],char critere[50],int position){
    for(int i=0;i<taille_tab;i++){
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

void filtre_profession(CLIENT tab[taille_tab],char critere[50],int position){
    for(int i=0;i<taille_tab;i++){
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

void filtre_cp(CLIENT tab[taille_tab],char critere[50],int position){
    for(int i=0;i<taille_tab;i++){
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

void filtre_age(CLIENT tab[taille_tab],char critere[50]){
    int critere_age;
    sscanf(critere,"%d",&critere_age);
    for(int i=0;i<taille_tab;i++){
        int jour, mois, annee,age;
        int validation=1;
        sscanf(tab[i].date_naissance, "%d/%d/%d", &jour, &mois, &annee);
        age=2025-annee;
        if (age!=critere_age || strlen(tab[i].date_naissance)==0){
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


void affiche_manquants(FILE* annuaire, CLIENT tab[taille_tab]){ //affiche une personne bizarre a la fin si la taille ne correspond pas au nombre de lignes du fichier
    //extrait_donnees(annuaire, tab); idem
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

    printf("nombre de clients pour lesquels les donnees sont manquantes : %d\n", compteur);
}

void sauvegarde(FILE* annuaire, CLIENT tab[taille_tab]){
    FILE * annuaire_sauvegarde = fopen("annuaire_sauvegarde.csv", "a+");//creation d'un annuaire temporaire
    if (annuaire_sauvegarde == NULL ){
        printf("Echec creation fichier \n");
        perror("fopen");
        exit(EXIT_FAILURE);
    }
    for (int i=0;i<taille_tab;i++){//ecrit toutes les modifications du tableau dans l'annuaire temporaire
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
    fopen(chemin,"a+");//ré-ouverture du nouvel annuaire pour pouvoir enchainer les fonctions
}

void modification_client(FILE* annuaire, CLIENT tab[taille_tab]){
    char tel_a_rechercher[50];
    printf("Entrez le numero de telephone du client a modifier : ");
    fgets(tel_a_rechercher,50,stdin);
    retrait_retour_ligne(tel_a_rechercher);
    int i=0;
    while(strcmp(tel_a_rechercher,tab[i].telephone)!=0&&i<taille_tab){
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
        fgets(nv_prenom, 50, stdin); // on utilise fgets et pas scanf car scanf gere mal les espaces
        retrait_retour_ligne(nv_prenom);
        strcpy(tab[i].prenom,nv_prenom);

        printf("Entrez un nom : ");
        char nv_nom[50];
        fgets(nv_nom, 50, stdin);
        retrait_retour_ligne(nv_nom);
        strcpy(tab[i].nom,nv_nom); // mais si on met 5000 ca va pas aller si on ajoute 3 personnes par exemple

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
            printf("Entrez un numero de telephone : ");
            fgets(nv_tel, 50, stdin);
            retrait_retour_ligne(nv_tel);
            for (int j=0;j<taille_tab;j++){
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
        //on n'enleve pas le retour a la ligne ici car sinon ca ne revient pas a la ligne pour la saisie du client d'apres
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
        sauvegarde(annuaire,tab);//modifie aussi dans l'annuaire
    }
}
