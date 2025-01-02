#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fonctions.h"

#define chemin "annuaire_exemple.csv"
#define taille_tab 5000

int main(){
    CLIENT tab[taille_tab];
    FILE * annuaire = fopen(chemin, "a+");
    if (annuaire == NULL ){
        printf("Echec ouverture fichier \n");
        perror("fopen");
        exit(EXIT_FAILURE);
    }
    extrait_donnees(annuaire,tab);//a laisser, elle nous sert pour toutes les fonctions principales, ca permet de nous en servir qu'une seule fois
    /*
    // MENU  (est ce que on le laisse dans le main ou on fait une fonction menu qu'on appelle dans le main ensuite?)on peut le laisser là je pense
    int choix = -1, choix_modif, choix_affichage, choix_verif, choix_sauvegarde; //on initialise choix a -1 pour pouvoir rentrer dans la boucle
    printf("Bonjour !\n");
    while(choix != 0){
        printf("\n");
        printf("Que souhaitez vous faire ?\n");
        printf("0. Quitter.\n");
        printf("1. Modifier le fichier.\n");
        printf("2. Afficher les donnees du fichier.\n");
        printf("3. Sauvegarder le fichier.\n");
        printf("\n");
        printf("Saisissez le numero correspondant a votre choix : \n");
        scanf("%d", &choix); //tester qu'il s'agit bien d'un entier

        switch(choix){ //tests du choix
        case 0: //si l'utilisateur decide de quitter
            printf("Vous avez choisi de quitter, etes-vous surs ?\n");
            printf("1. Oui\n");
            printf("0. Non\n");
            printf("Saisissez le numero correspondant a votre choix : \n");
            scanf("%d", &choix_verif);

            switch(choix_verif){ //tests de verification du choix
            case 1:
                break;

            case 0:
                choix = -1; // Réinitialise pour rester dans la boucle
                break;

            default : //si le choix est different de 0 ou 1
                printf("Cette option n'existe pas.\n");
            }
            break;


        case 1: //si l'utilisateur a choisi de modifier le fichier
            printf("Vous avez choisi de modifier le fichier.\n");
            printf("Que souhaitez-vous modifier ?\n");
            printf("1. Ajouter un client.\n");
            printf("2. Modifier les donnees d'un client.\n");
            printf("3. Supprimer un client.\n");
            printf("4. Revenir au menu principal.\n");
            printf("\n");
            printf("Saisissez le numero correspondant a votre choix : \n");
            scanf("%d", &choix_modif);

            switch(choix_modif){ //tests du choix
            case 1: //si l'utilisateur a choisi d'ajouter un client
                printf("Vous avez choisi d'ajouter un client, etes-vous surs ?\n");
                printf("1. Oui\n");
                printf("0. Non\n");
                printf("Saisissez le numero correspondant a votre choix : \n");
                scanf("%d", &choix_verif);

                switch(choix_verif){ //tests de verification du choix
                case 1:
                    ajout_client(annuaire, tab);
                    break;

                case 0:
                    break;

                default :
                    printf("Cette option n'existe pas.\n");
                }

                break;

            case 2: //si l'utilisateur a choisi de modifier un client
                printf("Vous avez choisi de modifier les donnees d'un client, etes-vous surs ?\n");
                printf("1. Oui\n");
                printf("0. Non\n");
                printf("Saisissez le numero correspondant a votre choix : \n");
                scanf("%d", &choix_verif);

                switch(choix_verif){ //tests de verification choix
                case 1:
                    // appel de la fonction
                    break;

                case 0:
                    break;

                default :
                    printf("Cette option n'existe pas.\n");
                }

                break;

            case 3: //si l'utilisateur a choisi de supprimer un client
                printf("Vous avez choisi de supprimer un client, etes-vous surs ?\n");
                printf("1. Oui\n");
                printf("0. Non\n");
                printf("Saisissez le numero correspondant a votre choix : \n");
                scanf("%d", &choix_verif);

                switch(choix_verif){ //tests de verification choix
                case 1:
                    suppression_client(annuaire, tab);
                    break;

                case 0:
                    break;

                default :
                    printf("Cette option n'existe pas.\n");
                }
                break;

            case 4: // si l'utilisateur a decide de retourner au menu principal
                    break;

            default :
                printf("Cette option n'existe pas.\n");
            }

            break;


        case 2: //si l'utilisateur a choisi d'afficher des donnees
            printf("Vous avez choisi d'afficher les donnees du fichier.\n");
            printf("Que souhaitez-vous afficher ?\n");
            printf("1. La liste de tous les clients (avec la possibilite d'y effectuer un tri)\n");
            printf("2. Toutes les donnees d'un client a partir de son nom, son prenom et son numero de telephone ou son adresse mel.\n"); // a modifier en fonction de ce qui a été compris;
            printf("3. Le nombre et de la liste de tous les clients pour lesquels des donnees sont manquantes dans l'annuaire.\n");
            printf("4. La liste des clients repondant a un critere donne. (Un filtre sur le nom, le prenom, la profession, le code postal, l'age)\n");
            printf("5. Revenir au menu princial.\n");
            printf("\n");
            printf("Saisissez le numero correspondant a votre choix : \n");
            scanf("%d", &choix_affichage);

            switch(choix_affichage){ // tests du choix
            case 1:
                printf("Vous avez choisi d'afficher tous les clients, etes-vous surs ?\n");
                printf("1. Oui\n");
                printf("0. Non\n");
                printf("Saisissez le numero correspondant a votre choix : \n");
                scanf("%d", &choix_verif);

                switch(choix_verif){ //tests de verification choix
                case 1:
                    affichage_client(annuaire, tab);
                    break;

                case 0:
                    break;

                default :
                    printf("Cette option n'existe pas.\n");
                }


                break;

            case 2: // si l'utilisateur a choisi d'afficher toutes les donnees d'un client
                printf("Vous avez choisi d'afficher toutes les donnees d'un client grace a des facteurs d'identification, etes-vous surs ?\n");
                printf("1. Oui\n");
                printf("0. Non\n");
                printf("Saisissez le numero correspondant a votre choix : \n");
                scanf("%d", &choix_verif);

                switch(choix_verif){ //tests de verification choix
                case 1:
                    affichage_nom_prenom_tel_mail(annuaire, tab);
                    break;

                case 0:
                    break;

                default :
                    printf("Cette option n'existe pas.\n");
                }

                break;
            case 3: // si l'utilisateur a choisi d'afficher les clients avec des donnees manquantes
                printf("Vous avez choisi d'afficher le nombre et de la liste de tous les clients ayant des donnees manquantes, etes-vous surs ?\n");
                printf("1. Oui\n");
                printf("0. Non\n");
                printf("Saisissez le numero correspondant a votre choix : \n");
                scanf("%d", &choix_verif);

                switch(choix_verif){ //tests de verification choix
                case 1:
                    affiche_manquants(annuaire, tab);
                    break;

                case 0:
                    break;

                default :
                    printf("Cette option n'existe pas.\n");
                }

                break;

            case 4: //si la personne veut afficher avec de filtres
                printf("Vous avez choisi d'afficher la liste des clients répondant a un critere donne, etes-vous surs ?\n");
                printf("1. Oui\n");
                printf("0. Non\n");
                printf("Saisissez le numero correspondant a votre choix : \n");
                scanf("%d", &choix_verif);

                switch(choix_verif){ //tests de verification choix
                case 1:
                    // appel de la fonction
                    break;

                case 0:
                    break;

                default :
                    printf("Cette option n'existe pas.\n");
                }

                break;

            case 5: // si la personne veut revenir au menu principal
                break;

            default :
                printf("Cette option n'existe pas.\n");
            }

            break;

        case 3:// si la personne veut sauvegarder le fichier
            printf("Vous avez choisi de sauvegarder le fichier. Ceci entrainera la creation d'un nouveau fichier. Etes-vous sur(e) de votre choix ?\n");
            printf("1. Oui\n");
            printf("0. Non\n");
            printf("Saisissez le numero correspondant a votre choix");
            scanf(%d,choix_sauvegarde);
            switch(choix_sauvegarde){
            case 1:
                sauvegarde(annuaire,tab);
                break;
            case 0:
                break;
            default:
                printf("Cette option n'existe pas.\n");

            }
            break;
        default :
                printf("Cette option n'existe pas.\n");
        }
    }
    printf("\n");
    printf("Merci, a bientot.\n");
    */
    // affiche_manquants(annuaire, tab);
    // affichage_client(annuaire, tab);
    // extrait_donnees(annuaire, tab);
    // printf("%s", tab[16].date_naissance);

//    int ind = 0;
//    char carac;
//    carac = fgetc(annuaire);
//    while(carac != '\n'){
//            ind++;
//            carac = fgetc(annuaire);
//    }
//    rewind()

    /*test ajout_client
    ajout_client(annuaire,tab);
    printf("%s",tab[5000].prenom);
    */
    // test affichage nom_prenom_tel_mail
    //affichage_nom_prenom_tel_mail(annuaire,tab);
    //

    //filtre(annuaire,tab);
    modification_client(annuaire,tab);
    fclose(annuaire);
    return EXIT_SUCCESS;
}
