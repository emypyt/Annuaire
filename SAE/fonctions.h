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
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : extrait chaque donnée et les mets dans un tableau d'éléments de type CLIENT
 */
void extrait_donnees(FILE* annuaire, CLIENT tab[taille_tab]) ; //emy

/**
 * @param[in] : chaine : char*
 * @post : supprime le caractere '\n' de fin de chaine
 */
void retrait_retour_ligne(char* chaine); //emy

/**
 * @param[in] : chaine : char*
 * @post : ajoute le caractere '\n' en fin de chaine
 */
void ajout_retour_ligne(char* chaine); //emy

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : ajoute un nouveau client
 */
void ajout_client(FILE* annuaire,CLIENT tab[taille_tab]) ; //emy et selena

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : supprime un client
 */
void suppression_client(FILE* annuaire,CLIENT tab[taille_tab]) ; //emy

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : recherche et affiche les donnees d'un client a partir de son nom, son prenom, son numero de telephone ou son adresse mail
 */
void affichage_nom_prenom_tel_mail(FILE* annuaire,CLIENT tab[taille_tab]); //selena

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : affiche le nombre et la liste de tous les clients pour lesquels des donnees sont manquantes dans l'annuaire
 */
void affiche_manquants(FILE* annuaire, CLIENT tab[taille_tab]); //emy


#endif // FONCTIONS_H_INCLUDED
