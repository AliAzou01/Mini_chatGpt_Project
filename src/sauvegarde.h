/**

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#ifndef __SAUVEGARDE_H__
#define __SAUVEGARDE_H__


/**
 * Cette fonction crée un fichier et écrit un texte dedans.
 * @param chemin : le chemin où le fichier sera créé.
 * @param text : le texte à écrire dans le fichier.
 * @return : EXIT_SUCCESS si l'opération réussie, EXIT_FAILURE sinon.
 */
int cree_fichier(char *chemin, char *text);



/**
 * Cette fonction ouvre un fichier en mode append.
 * @param chemin : le chemin du fichier à ouvrir.
 * @return : le descripteur de fichier si l'ouverture réussie, EXIT_FAILURE sinon.
 */
int ouvre_fichier(char *chemin);



/**
 * Cette fonction écrit dans un fichier à partir d'un descripteur de fichier.
 * @param descripteur_fichier : le descripteur du fichier ouvert en mode append.
 * @param text : le texte à écrire dans le fichier.
 * @return : EXIT_SUCCESS si l'opération réussie, EXIT_FAILURE sinon.
 */
int ecrire_dans_fichier(int descripteur_fichier, char *text);



#endif


