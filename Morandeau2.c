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

/* initialise une Liste ï¿½ vide */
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

bool estPasVide(Liste l)
{
    return l != NULL ;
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
/**FONCTIONS ECRITE PAR MOI !*/
bool UnPlusDeuxEgalTrois(Liste l){
    if(estVide(l)){
        return TRUE;
    } else if (estVide(suite(l))){
        return premier(l) == 0;
    }else if (estVide(suite(suite(l)))){
        return premier(l)+premier(suite(l)) == 0;
    } else{
        return premier(l) + premier(suite(l)) == premier(suite(suite(l)));
    }

}

bool Croissante(Liste l){
    if(estVide(l)) return TRUE;
    while(estPasVide(suite(l))){
        if(premier(l) > premier(suite(l)))
            return FALSE;
        else {
            l = suite(l);}
    }
    return TRUE;//cas ou la liste est de longueur une, ne rentre pas dans la boucle ou le if
}

int NombreMemePositionIT(Liste L1, Liste L2){
    int resultat=0;
    while(estPasVide(L1) && estPasVide(L2)){
        if(premier(L1)==premier(L2)) resultat++;
        L1= suite(L1);
        L2= suite(L2);
    }
    return resultat;
}
int NombreMemePositionREC(Liste L1, Liste L2){
    if(estVide(L1)|| estVide(L2)) return 0;
    if(premier(L1)==premier(L2)) return NombreMemePositionIT(suite(L1), suite(L2))+1;
    else return NombreMemePositionREC(suite(L1), suite(L2));
}
//Fonction NombreMemePosition en recursive terminale avec ss fonction
int Aux_NMPREC_ssfunc(Liste L1, Liste L2, int res){
    if(estVide(L1)|| estVide(L2)) return res;
    if(premier(L1)==premier(L2)) return Aux_NMPREC_ssfunc(suite(L1), suite(L2), res+1);
    else return Aux_NMPREC_ssfunc(suite(L1), suite(L2), res);
}
int NombreMemePositionREC_SSfunc(Liste L1, Liste L2){
    int resultat;
    resultat = Aux_NMPREC_ssfunc(L1, L2, 0);
    return resultat;
}
//Fonction NombreMemePosition en recursive terminale avec ss procedure
void Aux_NMPREC_ssproc(Liste L1, Liste L2, int *res){
    if(estVide(L1)|| estVide(L2)){}
    else{
        if(premier(L1)==premier(L2)) {
            *res = *res+1;
            Aux_NMPREC_ssproc(suite(L1), suite(L2), res);
        }
        else  {
            Aux_NMPREC_ssproc(suite(L1), suite(L2), res);
        }
    }
}

int NombreMemePositionREC_SSproc(Liste L1, Liste L2){
    int resultat;
    Aux_NMPREC_ssproc(L1, L2, &resultat);
    return resultat;
}
//Fin Nombre Meme Position

Liste FoncVireDernierREC(Liste l){
    Liste res;
    if(estVide(l) || estVide(suite(l))){
        initVide(&res);
        return res;
    }else{
        return ajoute(premier(l), FoncVireDernierREC(suite(l)));
    }
}

Liste FoncVireDernierIT(Liste l){
    Liste res;
    if(estVide(l) || estVide(suite(l))){
        initVide(&res);
        return res;
    }else{
        initVide(&res);
        empile(premier(l), &res);
        l= suite(l);
        Liste tmp = res;

        while(estPasVide(suite(l))){
            tmp->suivant = ajoute(premier(l), NULL);
/*            tmp->suivant->nombre = premier(l); // Copie la valeur
            tmp->suivant->suivant = NULL; // Initialise le suivant à NULL*/
            tmp=tmp->suivant;
            l= suite(l);
        }
        return res;
    }
}

void AjouteDevantPremierZero(Liste *l, int x){
    if(estVide(*l)){
        empile(x, l);
    }else{
        if(premier(*l)==0){
            *l = ajoute(x, *l);
            return;
        }else{
            AjouteDevantPremierZero(&((*l)->suivant), x);
        }
    }
}

void AjouteDevantDernierZeroREC(Liste *l, int x, bool *vu){
    if(estVide(*l)){
        if(NOT *vu){
            *l = ajoute(x, *l);
        }
    }else{
        if(premier(*l)==0){
            *vu=TRUE;
        }    //else
        AjouteDevantDernierZeroREC(&((*l)->suivant), x, vu);
        if(premier(*l)==0 && *vu){
            *l = ajoute(x, *l);
            *vu = FALSE;
        }
    }
}

void ADDZ(int x, Liste *l){
    bool vu = FALSE;
    AjouteDevantDernierZeroREC(l, x, &vu);
}


void AjouteDevantDernierZeroIT(int x, Liste *l){
    Liste* P = l;
    Liste* M = NULL;

    while(*P!=NULL){
        if(premier(*P)==0){
            M=P;
        }
        P = (&((*P)->suivant));
    }
    if(M!=NULL){
        *M = ajoute(x, *M);
    }else{
        *P = ajoute(x, NULL);
    }
}

void BisADDZ(int x, Liste *l, Liste* m){
    if(*l==NULL){
        if(estPasVide(*m)){
            *m = ajoute(x, *m);
        }else{
            *l= ajoute(x, *l);
        }
    }else{
        if(premier(*l)==0){
            BisADDZ(x, (&((*l)->suivant)), l);
        }else{
            BisADDZ(x, (&((*l)->suivant)), m);
        }
    }
}

void AjouteDevantDernierZeroREC_term(int x, Liste *l){
    Liste m;
    initVide(&m);
    BisADDZ(x, l, &m);
}

/**TIC*/

void Tic(Liste *liste){
    while(estPasVide(*liste) && (premier(*liste)!=0)){
        *liste = ajoute(0, *liste);
        liste = &((*liste)->suivant->suivant);
    }
    while(estPasVide(*liste)&& premier(*liste)==0){
        depile(liste);
    }
}


/**MAIN*/
int main(int argc, char** argv)
{
    Liste l ;

    initVide (&l) ;

    poup(l) ;

    empile(4, &l) ;

    poup(l) ;

    empile(5, &l) ;
    empile(6, &l) ;
    empile(7, &l) ;
    empile(8, &l) ;
    empile(9, &l) ;

    poup(l) ;

    VireDernier_rec  (&l) ;
    VireDernier_iter (&l) ;
    depile(& l) ;

    poup(l) ;

    VideListe(&l);


    Liste vide;
    Liste longueur1;
    Liste longueur2;
    Liste longueur3;
    Liste longueur3Z;
    Liste longueur3CR;
    Liste longueur3UPDET;
    Liste longueur6;
    Liste forTic;
    initVide(&vide);
    initVide(&forTic);
    initVide(&longueur1);
    initVide(&longueur2);
    initVide(&longueur3);
    initVide(&longueur3Z);
    initVide(&longueur3UPDET);
    initVide(&longueur3CR);
    initVide(&longueur6);
    empile(3, &longueur1);
    empile(2, &longueur2);empile(3, &longueur2);
    empile(3, &longueur3);empile(0, &longueur3);empile(2, &longueur3);
    empile(3, &longueur3CR);empile(1, &longueur3CR);empile(2, &longueur3CR);
    empile(6, &longueur3UPDET);empile(3, &longueur3UPDET);empile(3, &longueur3UPDET);
    empile(6, &longueur6);empile(5, &longueur6);empile(4, &longueur6);empile(0, &longueur6);empile(2, &longueur6);empile(1, &longueur6);
    empile(1, &forTic);empile(2, &forTic);empile(0, &forTic);empile(0, &forTic);empile(9, &forTic);empile(8, &forTic);
    empile(0, &forTic);empile(0, &forTic);empile(0, &forTic);empile(2, &forTic);empile(7, &forTic);empile(3, &forTic);
    empile(0, &longueur3Z);empile(1, &longueur3Z);empile(0, &longueur3Z);


    /**UN PLUS DEUX EGAL TROIS affichage*/
    printf("************ UN PLUS DEUX EGAL TROIS TEST ************\n");
    printf("UPDET liste vide (vrai) : %d\n", UnPlusDeuxEgalTrois(vide));
    printf("UPDET longueur 1 (faux) : %d\n", UnPlusDeuxEgalTrois(longueur1));
    printf("UPDET longueur 2 (faux) : %d\n", UnPlusDeuxEgalTrois(longueur2));
    printf("UPDET longueur 3 (faux) : %d\n", UnPlusDeuxEgalTrois(longueur3));
    printf("UPDET longueur 3 (vrai) : %d\n", UnPlusDeuxEgalTrois(longueur3UPDET));
    printf("\n");
    /**CROISSANTE affichage*/
    printf("************ CROISSANTE TEST ************\n");
    printf("CROISSANTE liste vide (vrai) : %d\n", Croissante(vide));
    printf("CROISSANTE longueur 1 (vrai) : %d\n", Croissante(longueur1));
    printf("CROISSANTE longueur 3 (vrai) : %d\n", Croissante(longueur3UPDET));
    printf("CROISSANTE longueur 3 (vrai) : %d\n", Croissante(longueur3UPDET));
    printf("CROISSANTE longueur 2 (faux) : %d\n", Croissante(longueur2));
    printf("CROISSANTE longueur 3 (faux) : %d\n", Croissante(longueur3));
    printf("\n");
    /**NombreMemePosition affichage*/
    printf("************ NBR MEME POS ITERATIF TEST ************\n");
    printf("NbrMemePos deux vide (0) : %d\n", NombreMemePositionIT(vide, vide));
    printf("NbrMemePos same len1 (1) : %d\n", NombreMemePositionIT(longueur1, longueur1));
    printf("NbrMemePos diff(3,2) (1) : %d\n", NombreMemePositionIT(longueur3UPDET, longueur2));
    printf("NbrMemePos same len3 (3) : %d\n", NombreMemePositionIT(longueur3UPDET, longueur3UPDET));
    printf("NbrMemePos diff(2,3) (0) : %d\n", NombreMemePositionIT(longueur2, longueur3CR));
    printf("NbrMemePos diff(3,2) (0) : %d\n", NombreMemePositionIT(longueur3, longueur2));
    printf("\n");
    printf("************ NBR MEME POS REC TEST ************\n");
    printf("NbrMemePos deux vide (0) : %d\n", NombreMemePositionREC(vide, vide));
    printf("NbrMemePos same len1 (1) : %d\n", NombreMemePositionREC(longueur1, longueur1));
    printf("NbrMemePos diff(3,2) (1) : %d\n", NombreMemePositionREC(longueur3UPDET, longueur2));
    printf("NbrMemePos same len3 (3) : %d\n", NombreMemePositionREC(longueur3UPDET, longueur3UPDET));
    printf("NbrMemePos diff(2,3) (0) : %d\n", NombreMemePositionREC(longueur2, longueur3CR));
    printf("NbrMemePos diff(3,2) (0) : %d\n", NombreMemePositionREC(longueur3, longueur2));
    printf("\n");
    printf("************ NBR MEME POS SS FUN TEST ************\n");
    printf("NbrMemePos deux vide (0) : %d\n", NombreMemePositionREC_SSfunc(vide, vide));
    printf("NbrMemePos same len1 (1) : %d\n", NombreMemePositionREC_SSfunc(longueur1, longueur1));
    printf("NbrMemePos diff(3,2) (1) : %d\n", NombreMemePositionREC_SSfunc(longueur3UPDET, longueur2));
    printf("NbrMemePos same len3 (3) : %d\n", NombreMemePositionREC_SSfunc(longueur3UPDET, longueur3UPDET));
    printf("NbrMemePos diff(2,3) (0) : %d\n", NombreMemePositionREC_SSfunc(longueur2, longueur3CR));
    printf("NbrMemePos diff(3,2) (0) : %d\n", NombreMemePositionREC_SSfunc(longueur3, longueur2));
    printf("\n");
    printf("************ NBR MEME POS SS PROC TEST ************\n");
    printf("NbrMemePos deux vide (0) : %d\n", NombreMemePositionREC_SSproc(vide, vide));
    printf("NbrMemePos same len1 (1) : %d\n", NombreMemePositionREC_SSproc(longueur1, longueur1));
    printf("NbrMemePos diff(3,2) (1) : %d\n", NombreMemePositionREC_SSproc(longueur3UPDET, longueur2));
    printf("NbrMemePos same len3 (3) : %d\n", NombreMemePositionREC_SSproc(longueur3UPDET, longueur3UPDET));
    printf("NbrMemePos diff(2,3) (0) : %d\n", NombreMemePositionREC_SSproc(longueur2, longueur3CR));
    printf("NbrMemePos diff(3,2) (0) : %d\n", NombreMemePositionREC_SSproc(longueur3, longueur2));
    printf("\n");

    printf("************ FonctVireDernierIT TEST ************\n");
    printf("FonctVireDernier vide ([]) : "); affiche_rec(FoncVireDernierIT(vide));
    printf("FonctVireDernier len1 ([]) : "); affiche_rec(FoncVireDernierIT(longueur1));
    printf("FonctVireDernier len2 [3,2] : "); affiche_rec(FoncVireDernierIT(longueur2));
    printf("FonctVireDernier len3 [2,0,3] : "); affiche_rec(FoncVireDernierIT(longueur3));
    printf("FonctVireDernier len3 [3,3,6] : "); affiche_rec(FoncVireDernierIT(longueur3UPDET));
    printf("FonctVireDernier len6 ([1,2,3,4,5,6]) : "); affiche_rec(FoncVireDernierIT(longueur6));
    printf("\n");
    printf("************ FonctVireDernierREC TEST ************\n");
    printf("FonctVireDernier vide ([]) : "); affiche_rec(FoncVireDernierREC(vide));
    printf("FonctVireDernier len1 ([]) : "); affiche_rec(FoncVireDernierREC(longueur1));
    printf("FonctVireDernier len2 [3,2] : "); affiche_rec(FoncVireDernierREC(longueur2));
    printf("FonctVireDernier len3 [2,0,3] : "); affiche_rec(FoncVireDernierREC(longueur3));
    printf("FonctVireDernier len3 [3,3,6] : "); affiche_rec(FoncVireDernierREC(longueur3UPDET));
    printf("\n");



    printf("************ AjouteDevantPremierZ TEST ************\n");
    AjouteDevantPremierZero(&vide, 42);affiche_rec(vide);
    AjouteDevantPremierZero(&longueur1, 42);affiche_rec(longueur1);
    AjouteDevantPremierZero(&longueur2, 42);affiche_rec(longueur2);
    AjouteDevantPremierZero(&longueur3Z, 42);affiche_rec(longueur3Z);
    AjouteDevantPremierZero(&longueur3, 42);affiche_rec(longueur3);
    printf("************ AjouteDevantDernierZ REC TEST ************\n");
    ADDZ(7, &longueur3Z);affiche_rec(longueur3Z);
    ADDZ(7, &vide);affiche_rec(vide);
    ADDZ(7, &longueur1);affiche_rec(longueur1);
    ADDZ(7, &longueur2);affiche_rec(longueur2);
    ADDZ(7,&longueur3);affiche_rec(longueur3);
    printf("************ AjouteDevantDernierZ IT TEST ************\n");
    AjouteDevantDernierZeroIT(7, &longueur3Z);affiche_rec(longueur3Z);
    AjouteDevantDernierZeroIT(7, &vide);affiche_rec(vide);
    AjouteDevantDernierZeroIT(7, &longueur1);affiche_rec(longueur1);
    AjouteDevantDernierZeroIT(7, &longueur2);affiche_rec(longueur2);
    AjouteDevantDernierZeroIT(7,&longueur3);affiche_rec(longueur3);
    printf("************ AjouteDevantDernierZ REC TERM TEST ************\n");
    AjouteDevantDernierZeroREC_term(62, &longueur3Z);affiche_rec(longueur3Z);
    AjouteDevantDernierZeroREC_term(62, &vide);affiche_rec(vide);
    AjouteDevantDernierZeroREC_term(62, &longueur1);affiche_rec(longueur1);
    AjouteDevantDernierZeroREC_term(62, &longueur2);affiche_rec(longueur2);
    AjouteDevantDernierZeroREC_term(62,&longueur3);affiche_rec(longueur3);
    printf("************ TIC TEST ************\n");
    Tic(&longueur3);affiche_rec(longueur3);
    Tic(&longueur3Z);affiche_rec(longueur3Z);
    initVide(&vide);
    Tic(&vide);affiche_rec(vide);
    printf("On test avec la liste d'exemple : ");
    affiche_rec(forTic);
    Tic(&forTic);affiche_rec(forTic);

    return 0;
}
