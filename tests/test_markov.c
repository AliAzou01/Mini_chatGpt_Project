

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include "../src/markov.h"
#include "../src/markov.c"
#include <time.h>

markov_chaine *factorySampleMarkov()
{
  int k = 6;

  markov_chaine *ch = creer_markov(k, time(NULL));

  ajouterEtat(ch, 12);
  ajouterEtat(ch, 39);
  ajouterEtat(ch, 23);

  quicksort(ch->espace_etats, 0, 2);

  augmenterPoids(ch, 12, 39);
  augmenterPoids(ch, 12, 39);
  augmenterPoids(ch, 12, 39);
  augmenterPoids(ch, 12, 23);
  augmenterPoids(ch, 23, 39);
  augmenterPoids(ch, 12, 12);

  return ch;
}

void test_swap()
{
  unsigned int a = 3;
  unsigned int b = 6;
  swap(&a, &b);
  assert(a == 6);
  assert(b == 3);
}

void test_freeLinkedList()
{
  linked_list *list = malloc(sizeof(linked_list));
  node *n1 = creer_noeud(1, 2);
  list->debut = n1;
  node *n2 = creer_noeud(1, 4);
  n1->next = n2;
  list->fin = n2;
  list->nbre_noeuds = 2;

  freeLinkedList(list->debut);

  assert(list->debut == NULL);
}

void test_quicksort()
{
  unsigned int arr[6] = {2, 0, 1, 4, 6, 3};
  quicksort(arr, 0, 5);
  for (size_t i = 0; i < 6; i++)
  {
    assert(arr[i] <= arr[i + 1]);
  }
}

void test_partition()
{
  unsigned int arr[3] = {1, 2, 0};
  unsigned int res = partition(arr, 0, 2);
  assert(0 <= res && res <= 0);
}

void test_trouverIndexEtat()
{

  markov_chaine *ch = factorySampleMarkov();

  quicksort(ch->espace_etats, 0, (ch->nbre_etats - 1));

  // Cas où on cherche un élement qui est dans le tableau
  unsigned int index = trouverIndexEtat(ch, 39);
  assert(index == 2);

  // Cas où on cherche un élement qui n'est dans le tableau
  index = trouverIndexEtat(ch, 88997);
  assert(index == -1);

  detruire_markov(ch);
}

void test_creer_noeud()
{
  node *noeud_test = creer_noeud(2, 3);

  if (noeud_test != NULL)
  {
    if ((noeud_test->from == 2) && (noeud_test->to) == 3 && (noeud_test->val) == 1)
    {
      return;
    }
  }

  free(noeud_test);
  assert(0);
}

void test_getNext()
{
  markov_chaine *ch = factorySampleMarkov();

  unsigned int etatSuivant = getNext(ch, 12);

  // Cas où l'état suivant existe.
  assert(etatSuivant != 0);

  etatSuivant = getNext(ch, 39);

  // Cas où l'état suivant n'existe pas.
  assert(etatSuivant == 0);
  detruire_markov(ch);
}

void test_augmenterPoids()
{
  markov_chaine *ch = factorySampleMarkov();

  unsigned int indexEtat = trouverIndexEtat(ch, 12);

  node *debut = ch->matrice_transition[indexEtat].rows->debut;

  while (debut != NULL)
  {
    if (debut->from == 12 && debut->to == 39)
    {
      assert(debut->val == 3);
      return;
    }
    debut = debut->next;
  }
  assert(0);
  detruire_markov(ch);
}

void test_convertirPoidsToProba()
{
  markov_chaine *ch = factorySampleMarkov();

  convertirPoidsToProba(ch);

  unsigned int indexEtat = trouverIndexEtat(ch, 12);
  node *debut = ch->matrice_transition[indexEtat].rows->debut;

  while (debut != NULL)
  {
    if(debut->from==12 && debut->to==39){
      assert(debut->val== ((double) 3 / 5));
    }
     if(debut->from==12 && debut->to==23){
      assert(debut->val== ((double) 1 / 5));
    }
     if(debut->from==12 && debut->to==12){
      assert(debut->val== ((double) 1 / 5));
    }
    debut=debut->next;
  }
  detruire_markov(ch);
}


void test_getProbabilite(){
  markov_chaine *ch = factorySampleMarkov();

  convertirPoidsToProba(ch);

  //Cas où la probabilité d'aller d'un état qui n'appartient pas à l'espace des états.
  assert(getProbabilite(ch,39,12) == 0);

  //Cas où la probabilité d'aller d'un état à un autre est nulle
  assert(getProbabilite(ch,39,12) == 0);

  //Cas où la probabilité d'aller d'un état à un autre n'est pas nulle
  assert(getProbabilite(ch,12,23) == ((double) 1 / 5));

  //Cas où la probabilité d'aller d'un état à un autre n'est pas nulle et que c'est le seul état suivant possible
  assert(getProbabilite(ch,23,39) == 1);

  detruire_markov(ch);
}


int main(int argc, char *argv[])
{
  printf("\n============ Running test function swap()\n");
  test_swap();
  printf("============ Test swap() : OK\n\n");

  printf("============ Running test function test_partition()\n");
  test_partition();
  printf("============ Test test_partition() : OK\n\n");

  printf("============ Running test function test_quicksort()\n");
  test_quicksort();
  printf("============ Test test_quicksort() : OK\n\n");

  printf("============ Running test function test_trouverIndexEtat()\n");
  test_trouverIndexEtat();
  printf("============ Test test_trouverIndexEtat() : OK\n\n");

  printf("============ Running test function test_creer_noeud()\n");
  test_creer_noeud();
  printf("============ Test test_creer_noeud() : OK\n\n");

  printf("============ Running test function test_getNext()\n");
  test_getNext();
  printf("============ Test test_getNext() : OK\n\n");

  printf("============ Running test function test_augmenterPoids()\n");
  test_augmenterPoids();
  printf("============ Test test_augmenterPoids() : OK\n\n");

  printf("============ Running test function test_convertirPoidsToProba()\n");
  test_convertirPoidsToProba();
  printf("============ Test test_convertirPoidsToProba() : OK\n\n");

  printf("============ Running test function test_getProbabilite()\n");
  test_getProbabilite();
  printf("============ Test test_getProbabilite() : OK\n\n");

  return EXIT_SUCCESS;
}