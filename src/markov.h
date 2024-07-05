/**
Fichier markov.h
*/
#ifndef __MARKOV_H__
#define __MARKOV_H__

/**
 * Structure de données pour représenter un nœud dans une liste chaînée.
 * @field from, L'indice du nœud source.
 * @field to, L'indice du nœud destination.
 * @field val, La valeur associée au noeud.
 * @field next, Un pointeur vers le nœud suivant dans la liste chaînée.
 */
typedef struct node
{
    unsigned int from;
    unsigned int to;
    double val;
    struct node *next;
} node;

/**
 * Structure de données pour représenter une liste chaînée.
 * @field nbre_noeuds, Le nombre de nœuds dans la liste chaînée
 * @field debut, Le pointeur vers le premier nœud de la liste chaînée
 * @field fin, Le pointeur vers le dernier nœud de la liste chaînée
 */
typedef struct linked_list
{
    int nbre_noeuds;
    node *debut;
    node *fin;
} linked_list;

/**
 * Structure de données pour représenter une matrice creuse dynamique, où seuls les éléments non nuls sont stockés.
 * @field rows, Un pointeur vers la première liste chaînée qui stocke les éléments non nuls de chaque ligne de la matrice.
 */
typedef struct sparse_matrice_dynamic
{
    linked_list *rows;
} sparse_matrice_dynamic;

/**
 * Structure de données pour représenter une chaîne de Markov.
 * @field nbre_etats Le nombre d'états dans la chaîne de Markov.
 * @field espace_etats Un tableau des états possibles de la chaîne de Markov.
 * @field matrice_transition Une matrice d'adjacence creuse représentant les transitions entre les états.
 */
typedef struct markov_chaine
{
    unsigned int nbre_etats;
    unsigned int *espace_etats;
    sparse_matrice_dynamic *matrice_transition;
} markov_chaine;

/**
 *Fonction qui initialise la chaîne de Markov et initialise srand avec une graine.
 *@param nbre_etats entier non signé representant le nombre des etats de la chaine à initialiser.
 *@param graine entier non-signé qui est la graine pour la génération aléatoire.
 *@return (ch) un pointeur sur une structure de type markov_t.
 *@requires nbre_etats > 0.
 *@requires graine,nbre°etats sont dans l'intervalle [0,2^32[.
 *@ensures la graine passée est utilisé le pseudo-aléatoire => pour srand().
 *@ensures alloue l'espace mémoire pour la sparse_matrice , ch->matrice_transition != NULL.
 *@ensures alloue l'espace mémoire pour le vecteur espace_etats , ch->espace_etats != NULL.
 */
markov_chaine *creer_markov(unsigned int nbre_etats, unsigned int graine);

/**
 * Fonction qui détruit une chaine de markov.
 * @param chaine un pointeur vers une structure markov_t.
 * @requires chaine != null.
 * @ensures  libere l'espace allouée lors de la création et manipulation de la chaine de markov.
 * @ensures  chaine->matrice_transition = null.
 * @ensures  chaine->espace_etats = null.
 * @ensures  chaine = null.
 */
void detruire_markov(markov_chaine *chaine);

/**
 * Ajout des états à la chaîne de markov.
 * @param chaine pointeur sur structure de type chaine de markov.
 * @param etats pointeur sur un tableau d'entiers non signés representant de maniere unique un mot.
 * @requires chaine != NULL && etats !=NULL && etat ∈ [0,2^32[.
 * @requires etat soit unique et n'est pas été inséré avant (cfr partie 2).
 * @ensures Lorsque tous les états auront été ajouté, la méthode va trier ch->espace_etats.
 */
void ajouterEtat(markov_chaine *chaine, unsigned int etat);

/**
 * Augmente le poids entre deux états.
 * @param chaine pointeur sur structure de type chaine de markov.
 * @param from entier non signé représentant l'état de départ.
 * @param to entier  non signé représentant l'état d'arrivé.
 * @requires chaine != NULL , from != NULL et to != NULL et  from, to ∈ [0,2^32[.
 * @requires from,to ∈ chaine->espace_etats.
 * @ensures Le noeud correspondant à la possibilité de passer de l'état (from) à l'état (to) a son attribut node->val quis augmente de 1.
 */
void augmenterPoids(markov_chaine *chaine, unsigned int from, unsigned int to);

/**
 * Fonction qui permet d'avoir la probabilité de passer d'un état à un autre.
 * @param from premier état.
 * @param to second état.
 * @requires from, to ∈ [0,2^32[.
 * @returns res, un double ∈ [0,1].
 * @ensures res = 0 si il n'y a aucune chance de passer de from à to sinon res  ∈ [0,1].
 */
double getProbabilite(markov_chaine *ch, unsigned int from, unsigned int to);

/**
 * Convertit les poids stockés parés la phase d'apprentissage en probabilités.
 * @param ch un pointeur vers une structure du type  markov_chaine.
 * @requires ch!=NULL.
 * @ensures pour tout noeud de chaque liste de sparce_matrice, noeud->val = (noeud->val)/(somme(noeudx->val)) où noeudx est chaque noeud de la liste.
 */
void convertirPoidsToProba(markov_chaine *ch);

/**
 * Etant donné un état en entré il génére l'état suivant parmi ses voisins.Par voisin on entend un autre état pour lequel la probabilité de s'y rendre est != 0.
 * Ce dernier étant choisi aléatoirement.
 * @requires chaine != null, etat
 * @return Si un noeud possede au moins un voisin la fonction retourne un double.
 * @return Si un noeud ne possede pas de voisin la fonction retourne 0.
 */
unsigned int getNext(markov_chaine *chaine, unsigned int etat);

/**
 * Alloue l'espace mémoire et affecte des valeurs initiales pour une structure de type noeud.Par défaut la valeur du poids passe à 1 à l'initialisation.
 * @returns Un pointeur vers une structure de type node.
 * @requires from!=null, to != null.
 * @ensures val != null, val->from = from , val->to = to , val->valeur=1  où val est le pointeur vers la structure du noeud créé.
 */
node *creer_noeud(int from, int to);

/**
 * Alloue l'espace mémoire pour la  matrice creuse et retourne un poinnteur vers cette derniére.
 * @param taille entier non signé representant le nombre d'etats dans la chaine de markov.
 * @requires taille!= null, taille > 0
 * @return pointeur vers une structure de type sparse_matrice_dynamic.
 */
sparse_matrice_dynamic *init_sparce_matrice(unsigned int taille);

/**
 * Permet de trouver l'index d'un état dans la liste des états de la chaîne de Markov.
 * @param chaine , un pointeur vers une structure de type chaîne de Markov
 * @param etat, un entier non signé représentant l'état.
 * @requires chaine != null && etat != null
 * @requires chaine->espace_etats soit trié
 * @return res, où res est un long qui représente l'index de l'état, la valeur est -1 si l'état n'est pas présent.
 * @ensures chaîne->espace_etats[res]= etat et où res est la valeur retournée par la fonction
 */
long trouverIndexEtat(markov_chaine *chaine, unsigned int etat);

/**
 *Partitionne un tableau d'entiers non trié en deux sous-tableaux autour d'un pivot.
 *@param arr Le tableau d'entiers à partitionner.
 *@param low L'indice de début du sous-tableau à partitionner.
 *@param high L'indice de fin du sous-tableau à partitionner.
 *@requires arr != null , low != null , high != null.
 *@ensures low <= result && result <= high.
 *@return L'indice de la partition
 */
unsigned int partition(unsigned int arr[], unsigned int low, unsigned int high);

/**
 * Trie un tableau d'entiers non signés non trié en utilisant l'algorithme quicksort.
 * @param arr Le tableau d'entiers  non signés à trier
 * @param low L'indice de début du sous-tableau à trier.
 * @param high L'indice de fin du sous-tableau à trier.
 * @requires arr != null , low != null , high != null.
 * @ensures que pour tout i dans [0,taille(arr)-2], arr[i]<=arr[i+1] où taille(x) est une fonction qui retourne la taille de la liste x.
 */
void quicksort(unsigned int *arr, unsigned int low, unsigned int high);

/**
 * Libère l'espace mémoire alloué pour une liste chaînée.
 * @param debut Le pointeur vers le début de la liste chaînée
 * @requires debut != null || debut est une liste chaînée vide
 * @ensures L'espace mémoire alloué pour la liste chaînée a été libéré
 */
void freeLinkedList(node *debut);

/**
 * Échange les valeurs de deux entiers.
 * @param a Le pointeur vers le premier entier(non signé).
 * @param b Le pointeur vers le deuxième entier( non signé).
 * @requires a != null && b != null
 * @ensures La valeur initialement stockée à l'emplacement a été échangée avec celle stockée à l'emplacement b,
 */
void swap(unsigned int *a, unsigned int *b);

#endif
