#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>

#define taille_tab 5100

typedef struct{
    char prenom[50];
    char nom[50];
    char ville[50];
    char cp[50];
    char telephone[50];
    char adresse_mel[50];
    char profession[50];
    char date_naissance[50];
    int age;
} CLIENT;

int nombre_lignes(CLIENT tab[taille_tab]);
int convertir_date(char* date);

int main(){
    CLIENT test1={"preTest1","nomTest1","viTest1","12345","00.00.00.00.00","mailTest1","proTest1","15/01/1969",56};
    CLIENT test2={"preTest2","nomTest2","viTest2","12345","11.11.11.11.11","mailTest2","proTest2","15/01/1969",56};
    CLIENT test3={"preTest3","nomTest3","viTest3","56789","","mailTest3","proTest3","15/01/1969",56};
    CLIENT tab_test[taille_tab]={test1,test2,test3};

    // tests de nombre_lignes()

    assert( nombre_lignes(tab_test) == 2);

    //assert( nombre_lignes(tab_test) == 0);
    //assert( nombre_lignes(tab_test) == 3);


    // tests de convertir_date()

    assert( convertir_date("15/01/2025") == 20250115 );
    //assert( convertir_date("15/01/2025") == 15012025 );

    assert( convertir_date("") == -1);
    //assert( convertir_date("") == 0);

    return 0;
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
