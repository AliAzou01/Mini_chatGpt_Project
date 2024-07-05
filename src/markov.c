/**
Fichier markov.c
*/
#include "markov.h"
#include "stdlib.h"
#include "stdio.h"

void swap(unsigned int *a, unsigned int *b)
{
    unsigned int temp = *a;
    *a = *b;
    *b = temp;
}

unsigned int partition(unsigned int arr[], unsigned int low, unsigned int high)
{
    unsigned int pivot = arr[high];
    unsigned int i = (low - 1);

    for (unsigned int j = low; j <= high - 1; j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quicksort(unsigned int *arr, unsigned int low, unsigned int high)
{
    if (low < high)
    {
        unsigned int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

long trouverIndexEtat(markov_chaine *chaine, unsigned int etat)
{
    unsigned int debut, milieu, fin;
    debut = 0;
    fin = chaine->nbre_etats - 1;
    while (debut <= fin)
    {
        milieu = (debut + fin) / 2;
        if (chaine->espace_etats[milieu] == etat)
        {
            return milieu;
        }
        if (chaine->espace_etats[milieu] > etat)
        {
            fin = milieu - 1;
        }
        else
        {
            debut = milieu + 1;
        }
    }
    return -1;
}

node *creer_noeud(int from, int to)
{
    node *el = calloc(1, sizeof(node));
    el->from = from;
    el->to = to;
    el->val = 1;
    return el;
}

sparse_matrice_dynamic *init_sparce_matrice(unsigned int taille)
{
    sparse_matrice_dynamic *el = calloc(1, sizeof(sparse_matrice_dynamic));
    el->rows = calloc(taille, sizeof(linked_list));
    return el;
}

markov_chaine *creer_markov(unsigned int nbre_etats, unsigned int graine)
{
    markov_chaine *el = calloc(1, sizeof(markov_chaine));
    el->espace_etats = calloc(nbre_etats, sizeof(unsigned int));

    // Le nombre  états augmentera au fur et à mesure que les états sont ajoutés.
    el->nbre_etats = 0;

    el->matrice_transition = init_sparce_matrice(nbre_etats);

    // Initialiser la graine pour la generation aléatoire
    srand(graine);
    return el;
}

void freeLinkedList(node *debut)
{
    if (debut != NULL)
    {
        freeLinkedList(debut->next);
        free(debut);
    }
}

void detruire_markov(markov_chaine *chaine)
{
    free(chaine->espace_etats);

    for (size_t i = 0; i < chaine->nbre_etats; i++)
    {

        freeLinkedList(chaine->matrice_transition->rows[i].debut);
    }

    free(chaine->matrice_transition->rows);
    free(chaine->matrice_transition);
    free(chaine);
}

void ajouterEtat(markov_chaine *chaine, unsigned int etat)
{

    chaine->espace_etats[chaine->nbre_etats] = etat;
    chaine->nbre_etats += 1;

    // CHerche à savoir si le tablequ est rempli, si oui trier le tableau afin de réduire le complexite en temps pour la recherche
    if ((sizeof(chaine->espace_etats) / sizeof(chaine->espace_etats[0])) - 1 == chaine->nbre_etats)
    {
        quicksort(chaine->espace_etats, 0, chaine->nbre_etats - 1);
    };
}

void augmenterPoids(markov_chaine *chaine, unsigned int from, unsigned int to)
{

    unsigned int index = trouverIndexEtat(chaine, from);
    // Si l'etat  de départ n'est pas trouvé, quitter.
    if (index == -1)
        return;

    linked_list *liste = &(chaine->matrice_transition->rows[index]);

    if (liste->debut == NULL)
    {
        // Véeifie si la liste est vide , si oui on initialise la chaine avec le noeud
        liste->debut = creer_noeud(from, to);
        liste->nbre_noeuds = 1;
        liste->fin = liste->debut;
    }
    else
    {
        // Recherche si le noeud existe déjà, si oui on augmente le poids.
        // Si non on ajoute le noeud à la  fin de la liste.
        node *currentNode = liste->debut;
        node *prevNode = NULL;
        while (currentNode != NULL)
        {
            if (currentNode->from == from && currentNode->to == to)
            {
                currentNode->val += 1;
                return;
            }
            else
            {
                prevNode = currentNode;
                currentNode = currentNode->next;
            }
        }
        currentNode = creer_noeud(from, to);
        prevNode->next = currentNode;
        liste->fin = currentNode;
        liste->nbre_noeuds += 1;
    }
}

unsigned int getNext(markov_chaine *chaine, unsigned int etat)
{

    unsigned int index = trouverIndexEtat(chaine, etat);

    if (index >= 0)
    {
        if (chaine->matrice_transition->rows[index].debut != NULL)
        {
            int random = rand() % (chaine->matrice_transition->rows[index].nbre_noeuds);

            node *el = chaine->matrice_transition->rows[index].debut;

            while (random > 0)
            {
                el = el->next;
                random--;
            }
            return el->to;
        }
    }
    return 0;
}

void convertirPoidsToProba(markov_chaine *ch)
{
    for (int i = 0; i < ch->nbre_etats; i++)
    {
        if (ch->matrice_transition->rows[i].debut != NULL)
        {
            int sum = 0;

            // Calcul de la somme de tous les poids
            node *currentNode = ch->matrice_transition->rows[i].debut;
            while (currentNode != NULL)
            {
                sum += currentNode->val;
                currentNode = currentNode->next;
            }

            // Calcul de la probabilité de passer de l'état ch->espace_etats[i] à chacun de ses voisins
            currentNode = ch->matrice_transition->rows[i].debut;
            while (currentNode != NULL)
            {
                currentNode->val = currentNode->val / (double)sum;
                currentNode = currentNode->next;
            }
        }
    }
}

double getProbabilite(markov_chaine *ch, unsigned int from, unsigned int to)
{
    long index = trouverIndexEtat(ch, from);

    if (index >= 0)
    {   
        unsigned int indexCasted=(unsigned int) index;
        node *currentNode = ch->matrice_transition->rows[indexCasted].debut;
        while (currentNode != NULL)
        {
            if (currentNode->from == from && currentNode->to == to)
                return currentNode->val;
            currentNode = currentNode->next;
        }
    }
    return 0;
}