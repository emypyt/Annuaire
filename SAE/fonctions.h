#ifndef FONCTIONS_H_INCLUDED
#define FONCTIONS_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fonctions.h"

#define chemin "annuaire_exemple.csv"
#define taille_tab 5000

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
 * @post : extrait chaque donnée et les mets dans un tableau d'elements de type CLIENT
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
 * @param[in] : tab : CLIENT
 * @post : trie tous les clients de tab dans l'ordre alphabetique des noms, en placant les clients n'ayant pas de nom en tete de liste
 */
void tri_selection_nom(CLIENT tab[taille_tab]); //emy

/**
 * @param[in] : tab : CLIENT
 * @post : trie tous les clients de tab dans l'ordre croissant des codes postaux, en placant les clients n'ayant pas de code postal en tete de liste
 */
void tri_selection_cp(CLIENT tab[taille_tab]); //emy

/**
 * @param[in] : tab : CLIENT
 * @post : trie tous les clients de tab dans l'ordre alphabetique des professions, en placant les clients n'ayant pas de profession en tete de liste
 */
void tri_selection_profession(CLIENT tab[taille_tab]); //emy

/**
 * @param[in] : tab : CLIENT
 * @post : trie tous les clients de tab dans l'ordre croissant des ages, en placant les clients n'ayant pas de date de naissance en tete de liste
 */
void tri_selection_naissance(CLIENT tab[taille_tab]); //emy

/**
 * @param[in] : date : char*
 * @param[out] : int
 * @post : convertit une date du format JJ/MM/AAAA au format AAAAMMJJ puis la renvoie
 */
int convertir_date(char* date); //emy

/**
 * @param[in] : date : char*
 *              jour : int
 *              mois : int
 *              annee : int
 * @post : calcule et affiche l'age du client dont la date de naissance est passee en parametre. Les variables jour, mois et annee correspondent a la date du jour
 */
void age_client(char* date, int jour, int mois, int annee);//emy

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : affiche la liste des donnees de tous les clients avec la possibilite de trier cette liste sur le nom, le code postal, la profession et la date de naissance
 */
void affichage_client(FILE* annuaire,CLIENT tab[taille_tab]); //emy

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : recherche et affiche les donnees d'un client a partir de son nom, son prenom, son numero de telephone ou son adresse mail
 */
void affichage_nom_prenom_tel_mail(FILE* annuaire,CLIENT tab[taille_tab]); //selena

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : affiche la liste des clients suivant le filtre et le critere donnes
 */
void filtre(FILE* annuaire,CLIENT tab[taille_tab]); //selena

/**
 * @param[in] : tab : CLIENT
 *                  critere : [char]
 *                  position : int
 * @post : affiche la liste des clients suivant le nom et le critere donnes
 */
void filtre_nom(CLIENT tab[taille_tab],char critere[50],int position); //selena

/**
 * @param[in] : tab : CLIENT
 *                  critere : [char]
 *                  position : int
 * @post : affiche la liste des clients suivant le prenom et le critere donnes
 */
void filtre_prenom(CLIENT tab[taille_tab],char critere[50],int position); //selena

/**
 * @param[in] : tab : CLIENT
 *                  critere : [char]
 *                  position : int
 * @post : affiche la liste des clients suivant la profession et le critere donnes
 */
void filtre_profession(CLIENT tab[taille_tab],char critere[50],int position); //selena

/**
 * @param[in] : tab : CLIENT
 *                  critere : [char]
 *                  position : int
 * @post : affiche la liste des clients suivant le code postal et le critere donnes
 */
void filtre_cp(CLIENT tab[taille_tab],char critere[50],int position); //selena

/**
 * @param[in] : tab : CLIENT
 *                  critere : [char]
 * @post : affiche la liste des clients suivant l'age et le critere donnes
 */
void filtre_age(CLIENT tab[taille_tab],char critere[50]); //selena

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : affiche le nombre et la liste de tous les clients pour lesquels des donnees sont manquantes dans l'annuaire
 */
void affiche_manquants(FILE* annuaire, CLIENT tab[taille_tab]); //emy

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : met a jour l'annuaire suivant le contenu du tableau
 */
void sauvegarde(FILE* annuaire, CLIENT tab[taille_tab]); //selena

/**
 * @param[in] : annuaire : FILE*
 *                   tab : CLIENT
 * @post : modifie un client dans l'annuaire et le tableau
 */
void modification_client(FILE* annuaire, CLIENT tab[taille_tab]); //selena



#endif // FONCTIONS_H_INCLUDED
