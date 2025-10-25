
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

typedef enum { FALSE, TRUE} bool;

/*************************************************/
/*                                               */
/*          definition type liste                */
/*                                               */
/*************************************************/

typedef struct Bloc
{
    int nombre;
    struct Bloc *suivant;
} Bloc;

typedef Bloc *Liste ;

/*************************************************/
/*                                               */
/*                predeclarations                */
/*                                               */
/*************************************************/

/* initialise une Liste � vide */
void initVide(Liste *L);

/* renvoie 1 si la Liste en parametre est vide, 0 sinon */
bool estVide(Liste l);

/* renvoie le premier element de la Liste en parametre */
int premier(Liste l);

/* renvoie une nouvelle Liste correspondant a celle en parametre, avec l'element x ajoute en haut de la pile */
Liste ajoute(int x, Liste l);

/* modifie la Liste en parametre: x est ajoute comme premier element */
void empile(int x, Liste* L);

/* renvoie une nouvelle Liste correspondant a celle en parametre sans son premier element */
Liste suite(Liste l);

/* modifie la Liste en parametre: le premier element est retire */
void depile(Liste* l);

/* affichage simple en recursif et en iteratif */
void affiche_rec(Liste l);
void affiche_iter(Liste l);

/* longueur en recursif et en iteratif */
int longueur_rec (Liste l);
int longueur_iter (Liste l);

/*  Elimination du dernier element en recursif et en iteratif  */
/*  VD est la sousprocedure utilitaire de la version recursive */
void VD (Liste *L);
void VireDernier_rec (Liste *L);
void VireDernier_iter (Liste *L);


/*************************************************/
/*                                               */
/*                briques de base                */
/*                                               */
/*************************************************/


void initVide( Liste *L)
{
    *L = NULL ;
}

bool estVide(Liste l)
{
    return l == NULL ;
}

int premier(Liste l)
{
    return l->nombre ;
}

Liste ajoute(int x, Liste l)
{
    Liste tmp = (Liste) malloc(sizeof(Bloc)) ;
    tmp->nombre = x ;
    tmp->suivant = l ;
    return tmp ;
}

void empile(int x, Liste *L)
{
    *L = ajoute(x,*L) ;
}

Liste suite(Liste l)
{
    return l->suivant ;
}


void depile(Liste *L)
{
    Liste tmp = *L ;
    *L = suite(*L) ;
    free(tmp) ;
}

/*************************************************/
/*                                               */
/*     Affiche, avec les briques de base         */
/*                                               */
/*************************************************/

void affiche_rec(Liste l)
{
    if(estVide(l))
        printf("\n");
    else
    {
        printf("%d ", premier(l));
        affiche_rec(suite(l));
    }
}


void affiche_iter(Liste l)
{
    Liste L2 = l;
    while(!estVide(L2))
    {
        printf("%d ", premier(L2));
        L2 = suite(L2);
    }
    printf("\n");
}

/*************************************************/
/*                                               */
/*     Longueur, sans les briques de base        */
/*                                               */
/*************************************************/

int longueur_rec (Liste l)
{
    if (l == NULL)
        return 0 ;
    else return (1 + longueur_rec(l->suivant)) ;
}


int longueur_iter (Liste l)
{
    Liste P = l;
    int cpt = 0 ;
    while (P ISNOT NULL)
    {   P = P->suivant ;
        cpt++ ;
    }
    return cpt ;
}

/*************************************************/
/*                                               */
/*       VireDernier,                            */
/*               sans les briques de base,       */
/*               ni le "->"                      */
/*                                               */
/*************************************************/

void VD (Liste *L)
// *L non NULL ie liste non vide
{
    if ( ((**L).suivant) == NULL )
        depile(L) ;   // moralement : depile(& (*L)) ;
    else VD (& ( (**L).suivant )) ;
}

void VireDernier_rec (Liste *L)
{
    if ( (*L) ISNOT NULL )
        VD(L);        // moralement : VD(& (*L)) ;
}

void VireDernier_iter (Liste *L)
{
    if ( (*L) ISNOT NULL)
    {
        while ( ((**L).suivant) ISNOT NULL )
            L = & ( (**L).suivant ) ;
        free(*L) ;
        *L = NULL ;
    }
}


/*************************************************/
/*                                               */
/*       Libere la memoire                       */
/*                                               */
/*************************************************/

void VideListe(Liste *L)
{
    if(NOT(estVide(*L)))
    {
        depile(L);
        VideListe(L);
    }

}


/*************************************************/
/***************LIST OF LIST METHODE**************/
/*************************************************/

typedef struct BlocOfList
{
    Liste liste;
    struct BlocOfList *suivant;
} BlocOfList;

typedef BlocOfList *ListOfList ;

void initVideL( ListOfList *L)
{
    *L = NULL ;
}

bool estVideL(ListOfList l)
{
    return l == NULL ;
}
ListOfList suiteL(ListOfList l)
{
    return l->suivant ;
}
Liste premierL(ListOfList l)
{
    return l->liste ;
}
ListOfList ajouteL(Liste l, ListOfList lol)
{
    ListOfList tmp = (ListOfList ) malloc(sizeof(BlocOfList )) ;
    tmp->liste = l ;
    tmp->suivant = lol ;
    return tmp ;
}
void empileL(Liste l, ListOfList *lol)
{
    *lol = ajouteL(l,*lol) ;
}

void affiche_recL(ListOfList l)
{
    if(estVideL(l))
        printf("\n");
    else
    {
        affiche_rec(premierL(l));
        affiche_recL(suiteL(l));
    }
}

/**PERMUTATIONS*/
ListOfList AETTL(int x, ListOfList l, int *compteur, int* compteurlol){
    //Ajoute x en Tete de Toutes les listes composante de l
    if(estVideL(l)){
        return l;
    }else{
        *compteur+=1;
        *compteurlol+=1;
        return ajouteL(ajoute(x, premierL(l)), AETTL(x, suiteL(l), compteur, compteurlol));
    }
}

ListOfList ATP(int x, Liste l, int* compteur, int *compteurlol){
    //Ajoute x a toute les positions de l
    // ATP( 4, [5,7,9] ) ->[[4,5,7,9],[5,4,7,9],[5,7,4,9],[5,7,9,4]]
    if(estVide(l)){
        Liste res;ListOfList resL;
        initVide(&res);
        initVideL(&resL);
        *compteur=*compteur+1;
        *compteurlol=*compteurlol+1;
        return ajouteL(ajoute(x, res), resL);
    }else{
        *compteur=*compteur+1;
        *compteurlol=*compteurlol+1;
        return ajouteL(ajoute(x, l), AETTL(premier(l), ATP(x, suite(l), compteur, compteurlol), compteur, compteurlol));
    }
}

Liste Concat(Liste l1, Liste l2){
    if(estVide(l1)){
        return l2;
    }else{
        return (ajoute(premier(l1), Concat(suite(l1), l2)));
    }
}
ListOfList ConcatL(ListOfList l1, ListOfList l2, int *compteur, int *compteurlol){
    if(estVideL(l1)){
        return l2;
    }else{
        *compteurlol=*compteurlol+1;
        return (ajouteL(premierL(l1),ConcatL(suiteL(l1), l2, compteur, compteurlol)));
    }
}

ListOfList ATLTP(int x, ListOfList l, int *compteur, int *compteurlol){
    // Ajoute Toute Liste Toute Position
    // ATLTP( 4, [[5,7,9],[2],[3,8],[]] )
    // -> [[4,5,7,9],[5,4,7,9],[5,7,4,9],[5,7,9,4],[4,2],[2,4],[4,3,8],[3,4,8],[3,8,4],[4]]
    if(estVideL(l)){
        ListOfList res;
        initVideL(&res);
        Liste tmp;
        initVide(&tmp);
        empileL(ajoute(x, tmp), &res);
        *compteur=*compteur+1;
        *compteurlol=*compteurlol+1;
        return res;
    }else if(estVideL(suiteL(l))){
        return ATP(x, premierL(l), compteur, compteurlol);
    }else{
        return ConcatL(ATP(x, premierL(l), compteur, compteurlol), ATLTP(x, suiteL(l), compteur, compteurlol), compteur, compteurlol);
    }
}

ListOfList Permutations(int n, int *compteur, int *compteurlol){
    if(n==0){
        ListOfList res;
        initVideL(&res);
        return res;
    }else{
        return ATLTP(n, Permutations(n-1, compteur, compteurlol), compteur, compteurlol);
    }
}

/*************************************************/
/*                                               */
/*           Main                                */
/*                                               */
/*************************************************/

void poup (Liste l)
{
    printf("Double Affichage \n") ;
    affiche_rec(l) ;
    affiche_iter(l) ;

    printf("Longueur en double %d %d \n\n",
           longueur_rec(l),
           longueur_iter(l)
    ) ;
}

int main(int argc, char** argv)
{

    Liste vide;
    Liste longueur1;
    Liste longueur2;
    Liste longueur3;
    Liste longueur6;
    initVide(&vide);
    initVide(&longueur1);
    initVide(&longueur2);
    initVide(&longueur3);
    initVide(&longueur6);
    empile(3, &longueur1);
    empile(2, &longueur2);empile(3, &longueur2);
    empile(3, &longueur3);empile(0, &longueur3);empile(2, &longueur3);
    empile(6, &longueur6);empile(5, &longueur6);empile(4, &longueur6);empile(0, &longueur6);empile(2, &longueur6);empile(1, &longueur6);

    ListOfList videL;
    ListOfList test;
    initVideL(&test);
    initVideL(&videL);
    empileL(vide, &test);empileL(longueur1, &test);empileL(longueur2, &test);

    int c=0;
    int nbr_malloc = 0;
    int nbr_malloclol = 0;

    printf("************ AETTL TEST ************\n");
    printf("AETTL DE 6, [[3, 2], [3], []] : \n");
    affiche_recL(AETTL(6, test, &c, &c));
    printf("AETTL DE 6, VIDE : \n");
    affiche_recL(AETTL(6, videL, &c, &c));
    printf("************ ATP TEST ************\n");
    printf("ATP DE 6, len3 [2,0,3] : \n");
    affiche_recL(ATP(6, longueur3, &c, &c));
    printf("ATP DE 6, VIDE : \n");
    affiche_recL(ATP(6, vide, &c, &c));
    printf("************ CONCAT TEST ************\n");
    printf("CONCAT de VIDE [2,0,3] : ");
    affiche_rec(Concat(vide, longueur3));
    printf("CONCAT de [1,2,3,4,5,6] [2,0,3] : ");
    affiche_rec(Concat(longueur6, longueur3));
    printf("************ ATLTP TEST ************\n");
    printf("ATLTP de 6, [[3, 2], [3], []] : \n");
    affiche_recL(ATLTP(6, test, &c, &c));
    printf("ATLTP de 6, [[]] : \n");
    affiche_recL(ATLTP(6, videL, &c,&c));
    printf("************ Permutations TEST ************\n");
    printf("PERMUTATIONS DE 3 : \n");
    affiche_recL(Permutations(3, &nbr_malloc, &nbr_malloclol));
    printf("Le compteur de malloc (ajoute x a une liste) : %d\n", nbr_malloc);
    printf("Le compteur de malloc de liste (ajoute l a une liste de liste) : %d\n\n", nbr_malloclol);
    printf("On observe qu'on a moins de malloc de bloc dans des listes que de chiffres au total \n");
    printf("dans nos permutations. 6 permutations de 3 chiffres, soit 18, et seulement 16 malloc a n=3 \n");
    printf("Plus n est grand, plus ce taux de compression augmente, 0.9 pour 3, 0.8 pour 4, 0.65 pour 7.. \n");
    printf("En revanche, il y a bien plus de malloc de bloc dans des listes de listes que de nombre \n");
    printf("de permutations. 3fois plus a n=3, 4 fois plus a n=4, 5.75x plus a n=7... \n\n");
    printf("PERMUTATIONS DE 8 (decommenter les lignes ci dessous. WARNING: ca fait 40320 listes a ecrire dans le terminal !) : \n");
    affiche_recL(Permutations(0, &nbr_malloc, &nbr_malloclol));
    nbr_malloc = 0;nbr_malloclol = 0;
    //printf("PERMUTATIONS DE 8 (max) : \n");
    //affiche_recL(Permutations(8, &nbr_malloc, &nbr_malloc));
    //printf("Le compteur de malloc (ajoute x a une liste) : %d\n", nbr_malloc);
    //printf("Le compteur de malloc de liste (ajoute l a une liste de liste) : %d\n\n", nbr_malloclol);


    return 0;
}




