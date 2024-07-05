

#include "sauvegarde.h"



// Niveau 1
// Q1
int cree_fichier(char *chemin, char *text)
{
    FILE *fichier;
    fichier = fopen(chemin, "w");

    if (fichier == NULL)
    {
        printf("Impossible d'ouvrir le fichier \n");
    }

    fprintf(fichier, "%s", text);
    fclose(fichier);

    printf("Le texte a été écrit dans le fichier \n");
    return EXIT_SUCCESS;
}

// Q2

int ouvre_fichier(char *chemin)
{
    FILE *fichier;
    fichier = fopen(chemin, "a");

    if (fichier == NULL)
    {
        printf("Impossible d'ouvrir le fichier \n");
    }

    printf("Le fichier est ouvert avec succès  \n");

    int descripteur_fichier;
    descripteur_fichier = fileno(fichier);

    return descripteur_fichier;
}

// Q3
int ecrire_dans_fichier(int descripteur_fichier, char *text)
{
    write(descripteur_fichier, text, strlen(text));
    printf("Le texte est bien ajouté\n");
    close(descripteur_fichier);
    printf("Le fichier est fermer avec succès\n");
    return EXIT_SUCCESS;
}




