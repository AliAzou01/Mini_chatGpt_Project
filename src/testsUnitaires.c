#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// Inclure le header correspondant
#include "sauvegarde.h"
int cree_fichier(char *chemin,char *text){
    FILE *fichier;
    fichier=fopen(chemin, "w");

    if (fichier == NULL) {
        printf("Impossible d'ouvrir le fichier \n");
    }

    fprintf(fichier, "%s", text); 
    fclose(fichier);  

    printf("Le texte a été écrit dans le fichier \n");
    return EXIT_SUCCESS;
}
int main() {
    char* chemin = "test.txt";
    char* text = "Bonjour le monde !";
    int ret = cree_fichier(chemin, text);

    // Le fichier doit être créé avec succès
    assert(ret == EXIT_SUCCESS);

    // Vérifier que le contenu du fichier est bien égal à "Bonjour le monde !"
    FILE* fp = fopen(chemin, "r");
    char content[100];
    fgets(content, sizeof(content), fp);
    fclose(fp);

    assert(strcmp(content, text) == 0);

    printf("Test unitaire réussi avec succès.\n");
    return 0;
}