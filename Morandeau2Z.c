

#include <stdio.h>
#include <stdlib.h>

/*************************************************/
/*                                               */
/*                sucre syntaxique               */
/*                                               */
/*************************************************/

#define AND &&
#define OR ||
#define ISNOT !=
#define NOT !
#define then

typedef enum {
    FALSE, TRUE
} bool;

typedef struct BlocZ {
    int valeur;
    struct BlocZ *next;
    struct BlocZ **prev;
} BlocZ;

typedef BlocZ*** access;

void initVideZ(access *l) {
    *l = NULL;
}

void ZAjouteAvant(int x, access *a){
    BlocZ *tmp = (BlocZ*) malloc(sizeof(BlocZ));
    tmp->valeur = x;
    if(*a==NULL){
        tmp->next=tmp;
        tmp->prev= &(tmp->next);
        *a = &(tmp->prev);
    }else{
        tmp->next=***a;
        tmp->prev=**a;
        ***a=tmp;
        **a=&tmp->next;
        *a=&tmp->prev;
    }
}

void affiche_iterZ(access l) {
    if(l != NULL) {
        BlocZ *L2 = **l;
        do {
            printf("val = %d ", L2->valeur);
            printf("val de prev = %d ", (*(L2->prev))->valeur);
            printf("val de next = %d ", (L2->next)->valeur);
            printf("\n");
            L2 = L2->next;
        } while (L2 != **l);
        printf("\n");
    }
}

int main(int argc, char **argv) {
    access l;
    initVideZ(&l);
    ZAjouteAvant(0, &l);
    affiche_iterZ(l);
    ZAjouteAvant(1, &l);
    affiche_iterZ(l);
    ZAjouteAvant(2, &l);
    affiche_iterZ(l);
    ZAjouteAvant(3, &l);
    affiche_iterZ(l);
    ZAjouteAvant(4, &l);
    affiche_iterZ(l);

}