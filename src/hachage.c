#include"hachage.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#define p 31

typedef struct noeud {
    char* mot;
    uint32_t ident;
    struct noeud *suivant;
} Noeud;

struct _hash_table{
    hashfunction *hash;
    uint32_t taille;
    Noeud **elements;
    uint32_t nbr_elements;
};

uint32_t puissance(uint32_t x1,uint32_t x2){
    uint32_t res=1;
    
    for(int i=0;i<x2;i++){
     
        res=res*x1;
    }
    return res;
}



uint32_t hash(char* mot,uint32_t size) {
    uint32_t res = 0;
    for (int i = 0; mot[i] != '\0'; i++) {
        res += mot[i]* puissance(p,i);
    };
    return res % size;
}



hash_table *creer_hash_table(uint32_t taille,hashfunction *hf) {
    hash_table *ht = malloc(sizeof(*ht));
    ht->hash = hf;
    ht->taille = taille;
    ht->elements = calloc(sizeof(Noeud*),ht->taille);
    ht->nbr_elements=0;
    return ht;
}



void detruire_hash_table(hash_table *ht) {
    for (uint32_t i = 0; i < ht->taille; i++)
    {
        while (ht->elements[i])
        {
            Noeud *tmp = ht->elements[i];
            ht->elements[i] = ht->elements[i]->suivant;
            free(tmp->mot);
            free(tmp);
        }
    }
    
    free(ht->elements);
    free(ht);
}

bool ajouter_hash_table(hash_table *ht,const char *mot,uint32_t ident){
    if(mot == NULL ) return false;
    uint32_t index = index_hash_table(ht,mot);

    if (rechercher_hash_table(ht,mot) != NULL) return false;
    //on crée un nouveau noeud
    Noeud *e = malloc(sizeof(*e));
    e->mot = strdup(mot);

    e->ident = ident;
    //on ajoute le noeud crée
    e->suivant = ht->elements[index];
    ht->elements[index] = e;
    ht->nbr_elements +=1;
    return true;

}

void afficher_hash_table(hash_table *ht){
    
    printf("Début de la Table :\n ");
    for(uint32_t i=0;i < ht->taille; i++){
        if(ht->elements[i] == NULL){
            printf("\t%i\t---\n",i);
        }else {
            printf("\t%i\t---\n",i);
            Noeud *tmp = ht->elements[i];
            while (tmp != NULL){
                printf("\"%s\" - ",tmp->mot);
                tmp = tmp->suivant;
            }
        }
    }
    printf("Fin de Table\n");
}



uint32_t index_hash_table(hash_table *ht,const char *mot){
    uint32_t res =(ht->hash(mot,ht->taille));
    return res;
}

char* *rechercher_hash_table(hash_table *ht,const char *mot){
    if(mot == NULL || ht == NULL) return NULL;
    size_t index = index_hash_table(ht,mot);

    Noeud *tmp = ht->elements[index];
    while (tmp !=NULL && strcmp(tmp->mot,mot) != 0)
    {
        tmp = tmp->suivant;
    }
    if (tmp == NULL) return NULL;
    return &tmp->mot;
    

}

uint32_t rechercher_hash_table_id(hash_table *ht,const char *mot){
    if(mot == NULL || ht == NULL) return NULL;
    size_t index = index_hash_table(ht,mot);

    Noeud *tmp = ht->elements[index];
    while (tmp !=NULL && strcmp(tmp->mot,mot) != 0)
    {
        tmp = tmp->suivant;
    }
    if (tmp == NULL) return NULL;
    return tmp->ident;
}

char* rechercher_mot(hash_table *ht, uint32_t ident) {
for (int i = 0; i < ht->taille; i++) {
        Noeud *e = ht->elements[i];
        while (e != NULL) {
            if (e->ident== ident) {
                return e->mot;
            }
            e = e->suivant;
        }
    }
    return NULL;
}


void *supprimer_hash_table(hash_table *ht,const char *mot){
    if(mot == NULL || ht == NULL) return false;
    size_t index = index_hash_table(ht,mot);

    Noeud *tmp = ht->elements[index];
    Noeud *prec = NULL;
    while (tmp !=NULL && strcmp(tmp->mot,mot) != 0)
    {
        prec = tmp;
        tmp = tmp->suivant;
    }
    if (tmp == NULL) return NULL ;
    if (prec == NULL){
        /* supression de la tête de la liste */
        ht->elements[index] = tmp->suivant;
    }else
    {
        /* supression en millieu ou fin de liste */
        prec->suivant = tmp->suivant;
    }
    
    free(tmp);
}





























