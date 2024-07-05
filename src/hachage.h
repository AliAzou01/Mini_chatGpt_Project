/**
Fichier hachage.h
*/
#ifndef __HACHAGE_H__
#define __HACHAGE_H__
#define p 31 //entier premier utilisée pour le calcul de hachage (La base).

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

// Vous travaillerez ici
typedef uint32_t (hashfunction) (const char*,uint32_t);
typedef struct _hash_table hash_table;


/**
 * Calcule la puissance d'un entier non signé de 32 bits.
 * 
 * @param x1 La base.
 * @param x2 L'exposant .
 * 
 * @requires x1 et x2 sont des entiers non signés de 32 bits valides et x1^x2 < uint32_t_MAX.
 * @ensures La fonction retourne la valeur de : x1^x2.
 * 
 */
uint32_t puissance(uint32_t x1,uint32_t x2);


/**
 * retourne un indice de hachage à partir d'une chaîne de caractères et d'une taille.
 * @param mot la chaine de caractere à hacher.
 * @param size La taille de la table de hachage.
 * @requires mot est une chaîne de caractères valide se terminant par le caractère nul ('\0') et size > 0.
 * @ensures La fonction retourne un entier assimiler a la chaîne de caractères "mot".
 *          L'indice retournée est toujours inférieure à size.
 */
uint32_t hash(char* mot,uint32_t size);

/**
 * Crée une nouvelle table de hachage avec la taille et la fonction de hachage donnée en parametre.
 * @param taille taille de la table de hachage.
 * @param hf Pointeur vers la fonction de hachage utilisé.
 * @requires taille > 0.
 *           hf est un pointeur non nul pointant sur une fonction de hachage valide.
 * @ensures La fonction crée une nouvelle table de hachage avec la taille et la fonction de hachage passé en parametre.
 *          La fonction retourne un pointeur vers la nouvelle table de hachage.
 */
hash_table *creer_hash_table(uint32_t size,hashfunction *hf);

/**
 * 
 * Détruit la table de hachage et libère toute la mémoire. 
 * @param ht Pointeur vers la table de hachage à détruire. 
 * @requires ht doit être une table de hachage valide.
 * @ensures Tous les noeuds de la table de hachage ont été libérés et la mémoire désallouée.
 * 
 */
void detruire_hash_table(hash_table *ht);


/**
 * Affiche le contenu de la table de hachage.
 * @param ht Pointeur pointant vers une table de hachage .
 * @requires ht est un pointeur  != NULL d'une table de hachage valide.
 * @ensures La fonction affiche le contenu de la table de hachage donné en parmetre.
 */
void afficher_hash_table(hash_table *ht);

/**
 * Ajoute un nouveau noeud à la table de hachage pour le mot et l'identifiant donné.
 * 
 * @param ht Pointeur vers la table de hachage.
 * @param mot Le mot à ajouter à la table de hachage.
 * @param ident Identifiant associé au mot.
 * @requires ht doit être une table de hachage valide et mot != nul.
 * @ensures La fonction retourne vrai si le mot a été ajouté et faux sinon.
 */
bool ajouter_hash_table(hash_table *ht,const char *mot,uint32_t ident);

/**
 * Supprime le noeud du mot associé de la table de hachage.
 * 
 * @param ht Pointeur vers la table de hachage.
 * @param mot  mot dont le noeud doit être supprimé .
 * @requires ht doit être une table de hachage valide et mot != NULL
 * @ensures Si le mot donné existe dans la table de hachage, il sera supprimé.
 * 
 */
void *supprimer_hash_table(hash_table *ht,const char *mot);


/**
 * Recherche un mot dans la table de hachage grace a son identifiant.
 * @param ht Pointeur vers la table de hachage.
 * @param ident L'identifiant du motà rechercher.
 * @requires ht != NULL
 * @requires ident > 0
 * @ensures Si un mot correspondant à l'identifiant est trouvé dans la table de hachage, la fonction renvoie le mot en qst.
 * @ensures Si aucun mot correspondant à l'identifiant n'est trouvé, la fonction renvoie NULL.
 */
char* rechercher_mot(hash_table *ht, uint32_t ident);


/**
 * Calcule l'index correspondant à la clé donnée dans la table de hachage.
 *
 * @param ht La table de hachage dans laquelle chercher l'index.
 * @param mot La clé dont on veut obtenir l'index.
 * @requires ht != NULL && mot != NULL && strlen(mot) >= 0 && ht->hash != NULL && ht->taille > 0 .
 * @ensures Le résultat est un index valide qui est un entier inclus dans [0 ,ht->taille-1[ .
 */
static uint32_t index_hash_table(hash_table *ht,const char *mot);



/**
 * Recherche un élément dans la table de hachage.
 * @param ht : table de hachage.
 * @param mot : le mot à rechercher.
 * @requires : ht != NULL et mot!= NULL.
 * @ensures : retourne un pointeur sur le mot si le mot est trouvé sinon NULL.
 */
char* *rechercher_hash_table(hash_table *ht,const char *mot);

/**
 * Renvoie l'Id du mot passée en parametre sur la table de hachage.
 * @param ht : table de hachage.
 * @param mot : le mot dont on recherche l'Id.
 * @requires : ht != NULL et mot!= NULL.
 * @ensures : retourne l'Id si le mot est trouvé et renvoie NULL sinon.
 */
uint32_t rechercher_hash_table_id(hash_table *ht,const char *mot);


#endif
