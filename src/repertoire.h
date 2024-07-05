
#include "markov.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <dirent.h>
#include <ctype.h>
#include <locale.h>




#ifndef _REPERTOIRE_H_
#define _REPERTOIRE_H_


//définition de la strecture de l'iterateur
typedef struct it_mots_s{
    FILE *fichier;
    char mot[100];
    int pos;
    int size;
    int fin_de_phrase;
}it_mots_t;




/**
 * Cette fonction convertit une chaîne de caractères en minuscules.
 * @param str : la chaîne de caractères à convertir.
 */
void transformee_en_minuscule(char *str);



/**
 * Cette fonction vérifie si un caractère se réfère à une fin de phrase.
 * @param c : le caractère à vérifier.
 * @return : 1 si le caractère est une fin de phrase, 0 sinon.
 */
int est_fin_de_phrase(char c);


/**
 * Cette fonction initialise un itérateur de mots.
 * @param iterateur : le pointeur vers la structure d'itérateur de mots.
 * @param chemin : le chemin du fichier à lire.
 */
void init_iterateur(it_mots_t *iterateur, char *chemin);


/**
 * Cette fonction récupère le mot suivant dans le fichier.
 * @param iterateur : le pointeur vers la structure d'itérateur de mots.
 * @return : 1 si le mot suivant a été récupéré, 0 sinon.
 */
int mot_suivant(it_mots_t *iterateur);



/**
 * Cette fonction ferme le fichier associé à l'itérateur de mots.
 * @param iterateur : le pointeur vers la structure d'itérateur de mots.
 */
void fermer_mot_iterateur(it_mots_t *iterateur);



/**
 * Crée une chaîne de Markov à partir d'une table de hachage contenant des mots et leurs fréquences.
 * @param ht Pointeur vers une table de hachage contenant les mots et leurs fréquences.
 * @return Un pointeur vers une structure markov_chaine allouée dynamiquement contenant la chaîne de Markov,
 *         ou NULL en cas d'erreur.
 */
markov_chaine *creer_chaine_markov(hash_table *ht);




/*
 * Parcourt un fichier en itérant sur chacun de ses mots et ajoute chaque mot à une table de hachage.
 * @param chemin_fichier Chemin d'accès au fichier à parcourir.
 * @param id Pointeur vers une variable qui contiendra le nombre de mots ajoutés à la table de hachage.
 * @param ht Pointeur vers une table de hachage préalablement initialisée.
 * @return 0 si l'opération s'est déroulée avec succès, une valeur négative en cas d'erreur.
 */
int itirer_iterateur(char *chemin_fichier, uint32_t *id,hash_table *ht);



#endif