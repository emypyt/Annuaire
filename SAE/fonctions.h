#ifndef FONCTIONS_H_INCLUDED
#define FONCTIONS_H_INCLUDED

/**
 * @file fonctions.h
 */

typedef struct{
    char prenom[50];
    char nom[50];
    char ville[50];
    char cp[50];
    char telephone[50];
    char adresse_mel[50];
    char profession[50];
    char date_naissance[50];
} CLIENT;


/**
 * @param[in] : annuaire_exemple.csv, prenom : annuaire et chaine qui contiendra le prenom
 * @post : renvoie le prenom d'un client
 *
 */
void extrait_prenom(FILE* annuaire, char* nom) ; //ne marche que pour la première ligne

/**
 * @param[in] : annuaire_exemple.csv, nom : annuaire et chaine qui contiendra le nom
 * @post : renvoie le nom d'un client
 *
 */
void extrait_nom(FILE* annuaire, char* nom) ; //ne marche que pour la première ligne

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : extrait chaque donnée et les mets dans un tableau d'éléments de type CLIENT
 */
void extrait_donnees(FILE* annuaire, CLIENT tab[5000]) ;

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : ajoute un nouveau client
 */
void ajout_client(FILE* annuaire) ;
#endif // FONCTIONS_H_INCLUDED
