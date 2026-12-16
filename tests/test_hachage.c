

#include<stdlib.h>
#include<assert.h>
#include<stdio.h>
#include <string.h>
#include"../src/hachage.h"
#include"../src/hachage.c"
#include <math.h>

void test_puissance(){
    assert(pow(4,5)==puissance(4,5));
    assert(pow(12,5)==puissance(12,5));
}

void test_hash() {
    char mot1[] = "hi";
    uint32_t size = 100;
    uint32_t resultat1 =0;

    resultat1 =104* pow(p,0);
    resultat1 +=105* pow(p,1);
    resultat1=resultat1 % size;

    uint32_t resultat2 = hash(mot1,size);

    assert(resultat1 == resultat2);

    char mot2[] = "world";
    uint32_t resultat3= 0;
    for(int i=0; mot2[i] != '\0';i++){
        resultat3 +=mot2[i]* puissance(p,i);
    }
    resultat3=resultat3 % size;

    uint32_t resultat4 = hash(mot2, size);

    assert(resultat3 == resultat4);

}

void test_creer_hash_table(){

    hash_table *h_table = creer_hash_table(20, &hash);

    assert(h_table != NULL);
    assert(h_table->taille == 20);
    assert(h_table->hash != NULL);
    assert(h_table->elements != NULL);
    assert(h_table->nbr_elements==0);


    free(h_table->elements);
    free(h_table);
}
void test_detruire_hash_table(){
   
    hash_table *h_table = creer_hash_table(10,&hash);
    detruire_hash_table(h_table);
    //assert(h_table == NULL);


}

void test_index_hash_table() {
    hash_table *h_table = creer_hash_table(10, &hash);

    char *mot1 = "test";
    uint32_t index1 = index_hash_table(h_table, mot1);
    assert(index1 >= 0 && index1 < 10);

    char *mot2 = "hello";
    index1 = index_hash_table(h_table, mot2);
    assert(index1 >= 0 && index1 < 10);

    char *mot3 = "Mama";
    index1 = index_hash_table(h_table, mot3);
    assert(index1 >= 0 && index1 < 10);

    detruire_hash_table(h_table);
}

void test_ajouter_hash_table(){
    hash_table *h_table = creer_hash_table(15, &hash);
    
    assert(ajouter_hash_table(h_table, "hello",1) == true);
    assert(h_table->elements[index_hash_table(h_table, "hello")] != NULL);
    assert(strcmp(h_table->elements[index_hash_table(h_table, "hello")]->mot, "hello") == 0);
    assert(ajouter_hash_table(h_table, "hello",1) == false);
    assert(ajouter_hash_table(h_table, NULL,0) == false);
    assert(h_table->nbr_elements==1);
    detruire_hash_table(h_table);
}

//la fonction retourne rien pour que on peut faire un test avec des assert().
void test_afficher_hash_table() {
    hash_table *h_table = creer_hash_table(10, &hash);
    ajouter_hash_table(h_table, "pomme",1);
    ajouter_hash_table(h_table, "poire",2);
    ajouter_hash_table(h_table, "cerise",3);
    ajouter_hash_table(h_table, "fraise",4);

    printf("affichage de la table:\n");
    afficher_hash_table(h_table);
    detruire_hash_table(h_table);
}

void test_rechercher_hash_table_id(){
    hash_table *h_table = creer_hash_table(5, &hash);
    ajouter_hash_table(h_table, "dimanche", 1);
    ajouter_hash_table(h_table, "lundi", 2);
    ajouter_hash_table(h_table, "mardi", 3);

    uint32_t id = rechercher_hash_table_id(h_table, "lundi");
    assert(id == 2);

    id = rechercher_hash_table_id(h_table, "jeudi");
    assert(id == NULL);

    detruire_hash_table(h_table);
}

void test_rechercher_hash_table() {

    hash_table *h_table = creer_hash_table(5, &hash);
    ajouter_hash_table(h_table, "dimanche", 1);
    ajouter_hash_table(h_table, "dimanche", 2);
    ajouter_hash_table(h_table, "mardi", 3);
    ajouter_hash_table(h_table, "mercredi", 4);
    ajouter_hash_table(h_table, "jeudi", 5);

    char** res1 = rechercher_hash_table(h_table, "dimanche");
    assert(res1 != NULL);
    assert(strcmp(*res1, "dimanche") == 0);


    char** res2 = rechercher_hash_table(h_table, "vendredi");
    assert(res2 == NULL);
    detruire_hash_table(h_table);

    hash_table *h_vide = creer_hash_table(3, &hash);
    char* res3 = rechercher_hash_table(h_vide, "samedi");
    assert(res3 == NULL);
    detruire_hash_table(h_vide);

}

void test_rechercher_mot() {
    hash_table *h_table = creer_hash_table(6, &hash);
    ajouter_hash_table(h_table, "dimanche", 1);
    ajouter_hash_table(h_table, "dimanche", 2);
    ajouter_hash_table(h_table, "mardi", 3);

    char* res1 = rechercher_mot(h_table, 1);
    assert(res1 != NULL);
    assert(strcmp(res1, "dimanche") == 0);
    
    char* res2 = rechercher_mot(h_table, 4);
    assert(res2 == NULL);

  
    detruire_hash_table(h_table);
}


void test_supprimer_hash_table(){
    hash_table *h_table = creer_hash_table(6, &hash);

    ajouter_hash_table(h_table, "dimanche", 1);
    ajouter_hash_table(h_table, "mardi", 3);

    char* res1 = rechercher_mot(h_table, 1);
    assert(res1 != NULL);
    assert(strcmp(res1, "dimanche") == 0);


    void* res = supprimer_hash_table(h_table, "dimanche");

    res1 = rechercher_mot(h_table, 1);
    assert(res1 == NULL);

    detruire_hash_table(h_table);
}


int main(int argc, char *argv[]){
    test_puissance();
    printf("===============================================================test puissance ok!\n");

    test_hash();
    printf("===============================================================test hash ok!\n");

    test_creer_hash_table();
    printf("===============================================================test creer_hash_table ok !\n");

    test_detruire_hash_table();
    printf("===============================================================test detruire_hash_table ok !\n");

    test_index_hash_table();
    printf("===============================================================test index_hash_table ok !\n");

    test_rechercher_hash_table_id();
    printf("=============================================================== test rechercher_hash_table_id ok !\n");

    test_ajouter_hash_table();
    printf("===============================================================test ajouter_hash_table ok !\n");

    test_afficher_hash_table();
    printf("=========si la fonction affiche  ses nom donc elle est juste (pomme,poire,cerise,fraise)====== ok !\n");

    test_rechercher_hash_table();
    printf("===============================================================test rechercher_hash_table!\n");

    test_rechercher_mot();
    printf("===============================================================test_rechercher_mot ok!\n");

    test_supprimer_hash_table();
    printf("===============================================================test supprimer_hash_table ok!\n");

    printf("==============================================================All test ok!\n");

  assert(1);
  return EXIT_SUCCESS;
}




