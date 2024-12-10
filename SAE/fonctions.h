#ifndef FONCTIONS_H_INCLUDED
#define FONCTIONS_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fonctions.h"
#define chemin "annuaire_exemple.csv"
#define taille_tab 5001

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
void extrait_donnees(FILE* annuaire, CLIENT tab[taille_tab]) ;

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : ajoute un nouveau client
 */
void ajout_client(FILE* annuaire,CLIENT tab[taille_tab]) ;

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : recherche et affiche les donnees d'un client a partir de son nom, son prenom, son numero de telephone ou son adresse mail
 */
void affichage_nom_prenom_tel_mail(FILE* annuaire,CLIENT tab[taille_tab]);

#endif // FONCTIONS_H_INCLUDED
