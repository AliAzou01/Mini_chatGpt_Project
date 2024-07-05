#include <stdio.h>
#include <stdlib.h>
#include "src/hachage.h"
#include "src/hachage.c"
#include "src/markov.h"
#include "src/markov.c"
#include "src/repertoire.h"
#include "src/repertoire.c"
#include "src/sauvegarde.h"
#include "src/sauvegarde.c"
#include <math.h>

void insertionSort(unsigned int arr[], int n)
{
    int i, key, j;
    for (i = 1; i < n; i++)
    {
        key = arr[i];
        j = i - 1;

        /* Move elements of arr[0..i-1], that are
           greater than key, to one position ahead
           of their current position */
        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

int main(int argc, char *argv[])
{
    hash_table *ht = creer_hash_table(50000, &hash);

    // remplissage de la table de hashage
    ouvre_fichier("./dataset/test.txt");
    uint32_t id = 1;
    // itirer_iterateur("./dataset/test.txt",(uint32_t *)&id,ht);
    iterer_repertoire("./dataset/", (uint32_t *)&id, ht);
    // afficher_hash_table(ht);

    markov_chaine *ch_markov = creer_chaine_markov(ht);

    printf("-*-**-%d\n", ht->nbr_elements - 1);

    printf("================================Hello");

    //quicksort(ch_markov->espace_etats,0,(ht->nbr_elements)-1);
    insertionSort(ch_markov->espace_etats, ht->nbr_elements);

    augmenterPoidsMarkov("./dataset/", ch_markov, ht);

    uint32_t el = ch_markov->espace_etats[0];

    
    int max_iteration = 100;
    cree_fichier("dataset/fichier_genere.txt", "");
    while (el != 0 && max_iteration > 0)
    {
        char *space = " ";
        char *mot = rechercher_mot(ht, el);

        ecrire_dans_fichier(ouvre_fichier("dataset/fichier_genere.txt"), strcat(mot, space));

        printf("%s ", rechercher_mot(ht, el));
        el = getNext(ch_markov, el);
        max_iteration--;
    }

    detruire_markov(ch_markov);
    detruire_hash_table(ht);

    return EXIT_SUCCESS;
}