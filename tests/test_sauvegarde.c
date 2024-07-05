
#include<stdlib.h>
#include<assert.h>
#include<string.h>
#include"../src/sauvegarde.h"
#include"../src/sauvegarde.c"


void test_cree_fichier() {
    char *chemin = "fichier_test.txt";
    char *text = "hello world\n";
    int result = cree_fichier(chemin, text);
    FILE *fichier = fopen(chemin, "r");
    char contenu[100];
    fgets(contenu, 100, fichier);
    fclose(fichier);
    assert(result == EXIT_SUCCESS);
    assert(strcmp(contenu, text) == 0);
}

void test_ouvre_fichier() {
    char *chemin = "fichier_test.txt";
    FILE *fichier = fopen(chemin, "w");
    fclose(fichier);
    int result = ouvre_fichier(chemin);
    assert(result != -1);
}

void test_ecrire_dans_fichier() {
    char *chemin = "fichier_test.txt";
    FILE *fichier = fopen(chemin, "w");
    fprintf(fichier, "hello ");
    fclose(fichier);
    int descripteur_fichier = ouvre_fichier(chemin);
    char *text = "world\n";
    int result = ecrire_dans_fichier(descripteur_fichier, text);
    fichier = fopen(chemin, "r");
    char contenu[100];
    fgets(contenu, 100, fichier);
    fclose(fichier);
    assert(result == EXIT_SUCCESS);
    assert(strcmp(contenu, "hello world\n") == 0);
}


int main(int argc, char *argv[])
{
  test_cree_fichier();
  printf("================================================creer fichier OK\n");
  test_ouvre_fichier();
  printf("================================================ouvre fichier OK\n");
  test_ecrire_dans_fichier();
  printf("================================================ecrire dans fichier OK\n");
  printf("================================================tous les tests sont OK!\n");
  return EXIT_SUCCESS;
}