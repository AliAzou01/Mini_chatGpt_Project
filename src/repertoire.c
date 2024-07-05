

#include"hachage.h"
#include"markov.h"
#include<time.h>
#include"repertoire.h"

// Niveau 2

// Convertit une chaîne de caractères en minuscules
void transformee_en_minuscule(char *str)
{
    for (int i = 0; str[i]; i++)
    {
        str[i] = tolower(str[i]);
    }
}

// Vérifie si un caractère se refere à une fin de phrase
int est_fin_de_phrase(char c)
{
    return c == '.' || c == '?' || c == '!';
}

// verifie si un caractere est une lettre mais en utf-8
// int is_utf8_alpha(const char *str) {
//     setlocale(LC_CTYPE, "en_US.UTF-8"); // Définir la locale UTF-8
//     wchar_t wstr[100];
//     mbstowcs(wstr, str, 100); // Convertir la chaîne UTF-8 en wchar_t
//     for (int i = 0; wstr[i] != L'\0'; i++) {
//         if (!iswalpha(wstr[i]) && !iswspace(wstr[i])) { // Vérifier si le caractère est une lettre alphabétique ou un espace
//             return 0;
//         }
//     }
//     return 1;
// }

// Initialise un itérateur de mots
void init_iterateur(it_mots_t *iterateur, char *chemin)
{
    iterateur->fichier = fopen(chemin, "r");
    iterateur->size = 0;
    iterateur->pos = 0;
    iterateur->fin_de_phrase = 0;
    memset(iterateur->mot, 0, sizeof(iterateur->mot));
}

int mot_suivant(it_mots_t *iterateur)
{
    iterateur->size = 0;
    iterateur->pos = 0;
    iterateur->fin_de_phrase = 0;
    memset(iterateur->mot, 0, sizeof(iterateur->mot));
    char c;

    while ((c = fgetc(iterateur->fichier)) != EOF)
    {
        
        if (isalpha(c) || isspace(c))
        {
            if (isspace(c) && iterateur->size > 0)
            {
                // Fin du mot, retourne la chaîne en minuscule
                iterateur->mot[iterateur->size] = '\0';
                
                transformee_en_minuscule(iterateur->mot);
                return 1;
            }
            else
            {
                // Ajoute le caractère au mot en cours
                iterateur->mot[iterateur->size++] = c;
            }
        }
        else if (est_fin_de_phrase(c))
        {
            iterateur->fin_de_phrase = 1;
        }else{
            if (isspace(c) && iterateur->size > 0)
            {
                // Fin du mot, retourne la chaîne en minuscule
                iterateur->mot[iterateur->size] = '\0';
                
                transformee_en_minuscule(iterateur->mot);
                return 1;
            }
            else
            {
                // Ajoute le caractère au mot en cours
                iterateur->mot[iterateur->size++] = c;
            }
        }
    }
    return 0;
}

void fermer_mot_iterateur(it_mots_t *iterateur)
{   
    iterateur->fichier=NULL;
    //fclose(iterateur->fichier);
}

int iterer_repertoire(char *chemin,uint32_t * id,hash_table * ht)
{
    DIR *repertoire = opendir(chemin);
    if (repertoire == NULL)
    {
        printf("probleme de lecture du repertoire \n");
    }

    struct dirent *fichier;
    if (repertoire != NULL)
    {
        
        while ((fichier = readdir(repertoire)) != NULL)
        {
            printf("je suis dans le repertoire : %s \n", chemin);
            printf("j'ai commencé l'itiration ...\n");
            printf("directory name (%s) \n", fichier->d_name );
            char * extension="";
            extension = strrchr(fichier->d_name, '.');
            printf("j'ai recuperé l'extention (%s) \n", extension);
            char *nom_fichier = fichier->d_name;
            printf("j'ai recuperé le nom du fichier (%s) \n", nom_fichier);
            //printf("bool %d", strcmp(extension, ".txt"));

            char * c1=malloc(sizeof(char)*(strlen(chemin)));
            char * c2=malloc(sizeof(char)*strlen(nom_fichier));
                
                strcpy(c1,chemin);
                strcpy(c2,nom_fichier);

                char * conc= strcat(c1,c2);
                printf("je suis dans le fichier %s\n", conc);

            if (extension!=NULL)
            {   
                printf("salam\n");
                itirer_iterateur(conc,id,ht);
                printf("nombre de mots trouvés: %d\n", *id);

                // free(c1);
                // free(c2);
            }else if (extension==NULL){
                // char* new_chemin = malloc(strlen(chemin) + strlen(nom_fichier) + 1); // allouer de la mémoire pour la chaîne concaténée
                // strcpy(new_chemin, chemin); // copier la première chaîne dans la chaîne concaténée
                // strcat(new_chemin, nom_fichier); // ajouter la deuxième chaîne à la fin de la chaîne concaténée
                // printf("le nouveau chemin: %s",new_chemin);
                printf("==========================={{{{{{{{{{{{{{{{{{{{{{{{}}}}}}}}}}}}}}}}}}}}}}}}==========================");
                char * c3 ;
                strcpy(c3,"/");
                strcat(conc,c3);
                printf("========================================================================================Hioo");
                iterer_repertoire(conc,id,ht);
            }
        }
    }
    closedir(repertoire);
    return 0;
}

int itirer_iterateur(char *chemin_fichier, uint32_t *id,hash_table *ht)
{
    it_mots_t *iterateur=malloc(sizeof(it_mots_t));
    init_iterateur(iterateur, chemin_fichier);

    
    printf("on est dans l'iterateur\n\n\n");

    while (mot_suivant(iterateur))
    {
        ajouter_hash_table(ht,iterateur->mot,*id);
        //printf("mot :%s a été ajouté.",iterateur->mot);
        *id = *id + 1;
    }

    fermer_mot_iterateur(iterateur);

    return 0;
}


markov_chaine * creer_chaine_markov(hash_table * ht){
    markov_chaine * ch=creer_markov(ht->nbr_elements,147);
    int il=0;
    for(uint32_t i=0;i < ht->taille; i++){
        if(ht->elements[i] != NULL ) {
            Noeud *tmp = ht->elements[i];
            while (tmp != NULL){
                ajouterEtat(ch,tmp->ident);
                il+=1;
                tmp = tmp->suivant;
            }
        }
    }

    printf("-*-**-%d\n",il);
    return ch;
}


void augmenterPoidsMarkov(char *chemin,markov_chaine * chaine, hash_table * table){
    DIR *repertoire = opendir(chemin);
    if (repertoire == NULL)
    {
        printf("probleme de lecture du repertoire \n");
    }

    struct dirent *fichier;
    if (repertoire != NULL)
    {
        
          while ((fichier = readdir(repertoire)) != NULL)
        {
            // printf("je suis dans le repertoire : %s \n", chemin);
            // printf("j'ai commencé l'itiration ...\n");
            // printf("directory name (%s) \n", fichier->d_name );
            char * extension="";
            extension = strrchr(fichier->d_name, '.');
            // printf("j'ai recuperé l'extention (%s) \n", extension);
            char *nom_fichier = fichier->d_name;
            // printf("j'ai recuperé le nom du fichier (%s) \n", nom_fichier);
            //printf("bool %d", strcmp(extension, ".txt"));

            char * c1=malloc(sizeof(char)*(strlen(chemin)));
            char * c2=malloc(sizeof(char)*strlen(nom_fichier));
                
                strcpy(c1,chemin);
                strcpy(c2,nom_fichier);

                char * conc= strcat(c1,c2);
                // printf("je suis dans le fichier %s\n", conc);

            if (extension!=NULL)
            {   
                // printf("salam\n");
                //itirer_iterateur(conc,id,ht);
                // printf("nombre de mots trouvés: %d\n", *id);
                augmenterPoidsMarkovAux(conc,chaine,table);

                // free(c1);
                // free(c2);
            }else if (extension==NULL){
                // char* new_chemin = malloc(strlen(chemin) + strlen(nom_fichier) + 1); // allouer de la mémoire pour la chaîne concaténée
                // strcpy(new_chemin, chemin); // copier la première chaîne dans la chaîne concaténée
                // strcat(new_chemin, nom_fichier); // ajouter la deuxième chaîne à la fin de la chaîne concaténée
                // printf("le nouveau chemin: %s",new_chemin);
                // printf("==========================={{{{{{{{{{{{{{{{{{{{{{{{}}}}}}}}}}}}}}}}}}}}}}}}==========================");
                char * c3 ;
                strcpy(c3,"/");
                strcat(conc,c3);
                // printf("========================================================================================Hioo");
                // iterer_repertoire(conc,id,ht);
                augmenterPoidsMarkov(conc,chaine,table);
            }
        }
   }
    closedir(repertoire);
    return 0;
}

void augmenterPoidsMarkovAux(char *chemin,markov_chaine * chaine, hash_table * table){
    
    it_mots_t *iterateur=malloc(sizeof(it_mots_t));
    char mot_precedent[100]="";
    char mot_present[100]="";
    init_iterateur(iterateur, chemin);

    
    // printf("on est dans l'iterateur markovaux**************************\n\n\n");
    
    while (mot_suivant(iterateur))
    {
        strcpy(mot_precedent,mot_present);
        strcpy(mot_present,iterateur->mot);
        // printf("%s\n",mot_present);
        // printf("%d\n",rechercher_hash_table_id(table,mot_precedent));
        // printf("%d\n",rechercher_hash_table_id(table,mot_present));
        augmenterPoids(chaine,rechercher_hash_table_id(table,mot_present),rechercher_hash_table_id(table,mot_precedent));
    }

    fermer_mot_iterateur(iterateur);

}



/*int main(){
    char *chemin = "mes_fichiers";
    cree_chaine_markov(chemin);
    return 0;
}

int main()
{   char *chemin = "../dataset/";
    //iterer_repertoire(chemin);
    it_mots_t iterateur;
    
    init_iterateur(&iterateur, chemin);
     int nb=0;
     printf("Hioo");
    //  itirer_iterateur(chemin,&nb);
    //  printf("nb= %d",nb);
    //  fermer_mot_iterateur(&iterateur);
    return 0;
}
*/