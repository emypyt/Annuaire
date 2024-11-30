#ifndef FONCTIONS_H_INCLUDED
#define FONCTIONS_H_INCLUDED

/**
 * @file fonctions.h
 */

typedef struct{
    char prenom;
    char nom;
    char ville;
    int cp;
    char telephone;
    char adresse_mel;
    char profession;
    char date_naissance;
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
#endif // FONCTIONS_H_INCLUDED
