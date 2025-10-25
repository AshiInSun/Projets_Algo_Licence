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
}bool;

typedef struct bloc_image
{ bool quatre ;
    struct bloc_image *hg, *hd, *bg, *bd ;
} bloc_image ;
typedef bloc_image *image ;

typedef struct BlocPile{
    char value;
    struct BlocPile *suivant;
} BlocPile;
typedef BlocPile *pile;

pile initPile(){
    pile tmp = NULL;
    return tmp;
}

pile ajoutePile(pile tas1, char x){
    pile tmp = (pile) malloc(sizeof(BlocPile));
    tmp->value=x;
    tmp->suivant = tas1;
    tas1=tmp;
    return tas1;
}

char premierElemPile(pile t){
    return t->value;
}

pile retirePile(pile t){
    if(t==NULL){
        return t;
    }else{
    pile tmp = (pile) malloc(sizeof(BlocPile));
    if(t->suivant==NULL){
        tmp = NULL;
    }else{
        tmp->value = (t->suivant)->value;
        tmp->suivant = (t->suivant)->suivant;
    }
    return tmp;
    }
}

void depilePileD(pile *t){
    if(*t==NULL){
        ///ne rien faire.
    }else {
        pile tmp = ((*t)->suivant);
        if(tmp==NULL){
            *t = NULL;
        }else{
            *t = (tmp);
        }

    }
}

void depilePile(pile *t){
    pile tmp = retirePile(*t);
    *t = tmp;
}

void affichePile(pile t){
    if (t==NULL){
        printf("\n");
    }else{
        printf("%c", t->value);
        affichePile(t->suivant);
    }
}

/***FONCTIONS***/

image Blanc(){
    image tmp = (image) malloc(sizeof(bloc_image));
    tmp->quatre = FALSE ;
    tmp->hg = NULL;tmp->hd = NULL;tmp->bg = NULL;tmp->bd = NULL;
    return tmp ;
}

image Noir(){
    image tmp = NULL;
    return tmp ;
}

image Compose(image i1,image i2,image i3,image i4){
    image tmp = (image) malloc(sizeof(bloc_image));

    tmp->quatre = TRUE;
    tmp->hg = i1;tmp->hd = i2;tmp->bg = i3;tmp->bd = i4;

    return tmp;
}

bool EstFeuille(image i){
    return(i == NULL OR i->quatre==FALSE);
}
bool EstNoirNaif(image i){
    return (i==NULL);
}
bool EstBlancNaif(image i){
    if(i!=NULL){
        return i->quatre==FALSE;
    }else{
        return FALSE;
    }
}

bool EstNoir(image i){
    if(i==NULL){
        return TRUE;
    }else if (i->quatre==TRUE){
        return EstNoir(i->hg) AND EstNoir(i->hd) AND EstNoir(i->bg) AND EstNoir(i->bd);
    }else{
        return FALSE;
    }
}

bool EstBlanc(image i){
    if(i==NULL){
        return FALSE;
    }else if(i->quatre==FALSE){
        return TRUE;
    }else{
        return EstBlanc(i->hg) AND EstBlanc(i->hd) AND EstBlanc(i->bg) AND EstBlanc(i->bd);
    }
}

/*float AireNaif(image i){ ///nul ! complexité n² vu qu'on utilise EstNoir et EstBlanc, on fait un passage dans l'arbre par noeud
    if(EstBlanc(i)){
        return 0;
    }else if(EstNoir(i)){
        return 1;
    }else{
        return 0.25 * (AireNaif(i->hg) + AireNaif(i->hd) + AireNaif(i->bg) + AireNaif(i->bd));
    }
}*/

float Aire(image i){
  if(i==NULL) {
      return 1;
  }else if(i->quatre==FALSE){
      return 0;
  }else{
      return
      0.25*( Aire(i->hg)+ Aire(i->hd)+ Aire(i->bg)+ Aire(i->bd));
  }
}



image TriangleBD(int p){
    if(p==0){
        return Blanc();
    }else{
        return Compose(
                Blanc(),
                TriangleBD(p-1),
                TriangleBD(p-1),
                Noir()
                );
    }
}

void Affichage(image i){
    if (EstNoirNaif(i)){
        printf("X");
    }else if(EstBlancNaif(i)){
        printf("o");
    }else{
        Affichage(i->hg);
        Affichage(i->hd);
        Affichage(i->bg);
        Affichage(i->bd);
        printf("*");
    }
}
void Affiche(image i){
    Affichage(i);
    printf("\n");
}

void AffichageProfondeur(image i, int p){
    if (EstNoirNaif(i)){
        printf("X%d", p);
    }else if(EstBlancNaif(i)){
        printf("o%d", p);
    }else{
        AffichageProfondeur(i->hg, p+1);
        AffichageProfondeur(i->hd, p+1);
        AffichageProfondeur(i->bg, p+1);
        AffichageProfondeur(i->bd, p+1);
        printf("*%d", p);
    }
}

void AfficheP(image i){
    AffichageProfondeur(i, 0);
    printf("\n");
}

image Majoritaire(image i){
    if(Aire(i)>0.5){
        return Noir();
    }else{
        return Blanc();
    }
}

void Arrondit(image *i, int p){
    if(p==0){
        //*i = Majoritaire(*i);
        float a = Aire(*i);
        if(a>0.5){
            *i = Noir();
        }else{
            *i = Blanc();
        }
    }else{
        if(!((*i)->hg==NULL OR ((*i)->hg)->quatre==FALSE)){
            Arrondit(&((*i)->hg), p-1);
        }
        if(!((*i)->hd==NULL OR ((*i)->hd)->quatre==FALSE)){
            Arrondit(&((*i)->hd), p-1);
        }
        if(!((*i)->bg==NULL OR ((*i)->bg)->quatre==FALSE)){
            Arrondit(&((*i)->bg), p-1);
        }
        if(!((*i)->bd==NULL OR ((*i)->bd)->quatre==FALSE)){
            Arrondit(&((*i)->bd), p-1);
        }
    }
}


/***On a defini un peu plus tot un type pile pour pouvoir faire l'affiche prefixe miroir facilement,
 * vu qu'on a besoin de commencer par la fin. Utiliser un tableau posait un peu des soucis, alors
 * j'ai préféré utiliser une structure de données plus adéquate.*/

image LectureFromPile(pile *arbre){
    if(arbre==NULL){
        return NULL;
    }else{
        char value = premierElemPile(*arbre);
        depilePile(arbre);
        if(value=='X'){
            return Noir();
        }else if(value=='o'){
            return Blanc();
        }else{  ///i.e. value == '*'
            return Compose(LectureFromPile(arbre), LectureFromPile(arbre), LectureFromPile(arbre), LectureFromPile(arbre));
        }
    }
}

image Lecture(){
    char c;
    pile pile1; pile1=NULL;
    while ((c = getchar()) != '!'){
        if(c=='X' OR c=='o' OR c=='*'){
            pile1 = ajoutePile(pile1, c);
        }
    }
    return (LectureFromPile(&pile1));
}

bool MemeDessin(image img1, image img2) {
    if (img1 == NULL && img2 == NULL) {
        return TRUE;
    }
    if (img1 == NULL || img2 == NULL) {
        return FALSE;
    }
    return (img1->quatre == img2->quatre) &&
           MemeDessin(img1->hg, img2->hg) &&
           MemeDessin(img1->hd, img2->hd) &&
           MemeDessin(img1->bg, img2->bg) &&
           MemeDessin(img1->bd, img2->bd);
}

int max(int i1, int i2, int i3, int i4){
    int max = i1;
    if(i2>max){
        max = i2;
    }
    if(i3>max){
        max = i3;
    }
    if(i4>max){
        max = i4;
    }
    return max;
}

int BisDam(image i, bool *dam, int *hauteur){
    if(i==NULL OR i->quatre==FALSE){
        *dam = FALSE;
        *hauteur = 0;
        return 0;
    }else{
        bool dhg; bool dhd; bool dbg; bool dbd;
        int h1;int h2;int h3;int h4;
        int res = BisDam(i->hg, &dhg, &h1) + BisDam(i->hd, &dhd, &h2) + BisDam(i->bg, &dbg, &h3) + BisDam(i->bd, &dbd, &h4);

        *hauteur = max(h1, h2, h3, h4);
        *hauteur += 1;

        if(*hauteur==1){
            if( EstBlancNaif(i->hg) AND
                EstBlancNaif(i->bd) AND
                EstNoirNaif(i->hd) AND
                EstNoirNaif(i->bg)){
                *dam = TRUE;
                return 1;
            }else{
                *dam = FALSE;
                return 0;
            }
        }else{

            if(dhg AND dhd AND dbg AND dbd AND (h1==h2==h3==h4)){
                *dam = TRUE;
                return res+1;
            }else{
                *dam = FALSE;
                return res;
            }
        }
    }
}

int CompteDamiers(image i){
    bool dam; int hauteur;
    return BisDam(i, &dam, &hauteur);
}

void InterUnion(image *i1, image *i2){////euhhh ça marche pas vraiment mais un peu quand meme
    bool noir=FALSE;
    if(EstNoirNaif(*i1)){
        noir = TRUE;
    }
    if(EstBlancNaif(*i2)){
        *i1=Blanc();
    }
    if(noir){
        *i2=Noir();
    }
    if( ((*i1)!=NULL AND (*i1)->quatre ==TRUE) AND
        ((*i2)!=NULL AND (*i2)->quatre ==TRUE)){ ///ie l'image est une composition totale
        InterUnion(&((*i1)->hg), &((*i2)->hg));
        InterUnion(&((*i1)->hd), &((*i2)->hd));
        InterUnion(&((*i1)->bg), &((*i2)->bg));
        InterUnion(&((*i1)->bd), &((*i2)->bd));
    }
}

int main() {
    image image1 = Compose(Blanc(), Compose(Blanc(), Noir(), Compose(Noir(), Blanc(), Noir(), Blanc()),Noir()), Blanc(), Noir());
    image imageCarreNoirMid =
            Compose(
                    Compose(Blanc(), Blanc(), Blanc(), Noir()),
                    Compose(Blanc(), Blanc(), Noir(), Blanc()),
                    Compose(Blanc(), Noir(), Blanc(), Blanc()),
                    Compose(Noir(), Blanc(), Blanc(), Blanc())
                    );

    printf("ON TEST SI LES TAS CA FONCTIONNE\n");
    pile test=NULL;
    test = ajoutePile(test, 'X');test = ajoutePile(test, 'x');test = ajoutePile(test, 'u');test = ajoutePile(test, 'I');
    affichePile(test);
    depilePile(&test);
    affichePile(test);
    depilePile(&test);
    depilePile(&test);
    depilePile(&test);

    affichePile(test);

    printf("FIN TEST TAS\n************************\n");
    Affiche(image1);
    Affiche(imageCarreNoirMid);
    AfficheP(imageCarreNoirMid);
    printf("a ecrire : ooooo*oooo*o*oooooo**!");
    image imageL = Lecture();
    printf("True ; %u\n", EstBlanc(imageL));
    printf("True ; %u\n", EstNoir(imageL));
    printf("a ecrire : XXXXX*XXXX*X*XXXXXX**!");
    image imageL2 = Lecture();
    printf("True ; %u\n", EstNoir(imageL2));
    printf("True ; %u\n", EstBlanc(imageL2));


    printf("TEST AIRE *************************\n");
    printf("tout blanc : %f\n", Aire(imageL));
    printf("tout noir : %f\n", Aire(imageL2));
    printf("lecture exemple aire : XoXoo*XXXXo**!\n");
    image imageAire = Lecture();
    printf("0.75 : %f\n", Aire(imageAire));

    printf("TRIANGLE\n");
    image triangle = TriangleBD(3);
    printf("cense etre :  oooooX*oooX*X*ooooX*oooX*X*X* : ");
    Affiche(triangle);


    printf("ARRONDI\n");
    printf("ecrire :XXXooX*oXXo*oooX**oXo*oXXoooXXX**oX**!\n");
    image arondi = Lecture();
    Arrondit(&arondi, 2);
    printf("cense rendre :  XXoXo*oXooX**\n");
    Affiche(arondi);

    printf("DAMIER\n");
    printf("ecrire :oXXo*oXXo*oXXo*oXXo**oXXo*oXXo*oXXo*oXXo**oXXo*oXXo*oXXo**oXXo*oXXo*XX*oooo*XXoooooo*o***!\n");
    image damier = Lecture();
    int r = CompteDamiers(damier);
    printf("censé rendre 15 : %d\n", r);


    printf("interunion\n");
    printf("oXoXXo*oXoX*oXX**!");
    image inter = Lecture();
    printf("XoXoXooX*ooXX*X**!");
    image union_ = Lecture();
    InterUnion(&inter, &union_);
    printf("doit afficher : oooXXo*ooooXX*X** et XXXoXoX*XooX*XX** :\n");
    Affiche(inter);
    Affiche(union_);
    return 0;
}
