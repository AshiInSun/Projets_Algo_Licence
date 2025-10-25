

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

typedef enum { false, true} bool;

int log2_entier(int x) {
    int result = 0;
    while (x > 1) {
        x /= 2;
        result++;
    }
    return result;
}

/*************************************************/
/*                                               */
/*            factorielle                        */
/*                                               */
/*************************************************/

long fact (int n){
    if (n==0) return 1 ;
    else return n * fact(n-1) ;
}

// itou avec un arg out => passage par adresse

void bisfact(int n, long * r)
{ if (n==0)
        *r=1.0 ;
    else { bisfact(n-1,r) ;
        *r = *r *n ;
    }
}

long fact2 (int n)
{ long r ;
    bisfact(n,&r) ;
    return r ;
}

/*************************************************/
/*                                               */
/*            Calcul de e                        */
/*                                               */
/*************************************************/

// d'après google,
// e = 2,7182818284 5904523536 0287471352 6624977572 4709369995
//       9574966967 6277240766 3035354759 4571382178 5251664274

float Efloat () {
    float e = 1.0;
    float facto = 1;
    //J'ai mis ici 1/facto>0.00000001 car e est un float est qu'on peut considérer que les float ont
    //max 7 chiffres significatif au niveau de la précision
    //Aller plus loin est inutile par conséquent
    for (int n = 1; 1/facto>0.00000001; n++) {
        facto = facto * n;
        e = e + 1/facto;
    }
    return e;
}

/*************************************************/

double Edouble () {
    double e = 1.0;
    double facto = 1;
    //meme problématique que précedemment, ce coup ci 15 chiffres de précision
    for (int n = 1; 1/facto>0.0000000000000001; n++) {
        facto = facto * n;
        e = e + 1/facto;
    }
    return e;
}

/*************************************************/

long double Elongdouble () {
    long double e = 1.0;
    long double facto = 1;
    //meme problématique que précedemment, ce coup ci 19 chiffres de précision
    for (int n = 1; 1/facto>0.00000000000000000001; n++) {
        facto = facto * n;
        e = e + 1/facto;
    }
    return e;
}

/*************************************************/
/*                                               */
/*            Suite Y                            */
/*                                               */
/*************************************************/

void afficheYfloat () {
    float e = Efloat();
    float y_res = e-1;
    for(int i=1; i<30; i++){
        printf("%f, ", y_res);
        y_res = i*y_res -1;
    }
    printf("\n *************************** \n");
}

/*************************************************/

void afficheYdouble () {
    double e = Edouble();
    double y_res = e-1;
    for(int i=1; i<30; i++){
        printf("%f, ", y_res);
        y_res = i*y_res -1;
    }
    printf("\n *************************** \n");
}

/*************************************************/

void afficheYlongdouble () {
    long double e = Elongdouble();
    long double y_res = e-1;
    for(int i=1; i<30; i++){
        printf("%Lf, ", y_res);
        y_res = i*y_res -1;
    }
    printf("\n *************************** \n");
}
/*On remarque une nette différence entre les floats et les double, mais les deux finissent par
devenir très grand à cause des erreurs de précision. Etonnament, on retrouver exactement le meme resultat
entre les double et les long double. */

/*************************************************/
/*                                               */
/*            Puissance                          */
/*                                               */
/*************************************************/


double power1 (double x, long n) {
    if(n == 0) {
        return 1;
    } else {
        //vu que x^n = 1/x^-n, on resoud le cas n négatif en changeant ça (on rentre dans ce if qu'au tout debut !!)
        if (n<0){
            return 1 / (x * power1(x, -n));
        }else{
            return x * power1(x, n - 1);
        }

    }
}

/*************************************************/

double power2a (double x, long n) {
    double result = 1.0;

    if(n<0){
        for(int i = 0; i < -n; i++) {
            result = result * x;
        }
        return 1/result;
    }else{
        for(int i = 0; i < n; i++) {
            result = result * x;
        }
    }
    return result;
}

/*************************************************/

double power2b (double x, long n) {
    double result = 1.0;
    while (n > 0) {
        result = result * x;
        n--;
    }
    return result;
}

/*************************************************/

void aux_power3(double x, long n, double* result) {
    if (n != 0) {
        *result = *result * x;
        aux_power3(x, n - 1, result);
    }
}

double power3 (double x, long n) {
    double result = 1.0;
    aux_power3(x, n, &result);
    return result;
}

/*************************************************/

double aux_power4(double x, long n, double result) {
    if (n == 0) {
        return result;
    } else {
        return aux_power4(x, n-1, result*x);
    }
}

double power4 (double x, long n) {
    return aux_power4(x, n, 1);
}

/*************************************************/

//   Observation (1+1/10^k)^(10^k) : rame : 8 en 1/2s, 9 en qqs s, 10 en 1m

double power5 (double x, long n)
{
    if (n == 0)
        return 1 ;
    else if (n % 2 == 0)
        return (power5(x,n/2)*power5(x,n/2)   ) ;
    else return (power5(x,n/2)*power5(x,n/2) *x) ;
}

/*************************************************/

double power6 (double x, long n) {
    if (n == 0) {
        return 1;
    } else {
        double y = power6(x, n/2);
        if (n % 2 == 0) {
            return y * y;
        } else {
            return y * y * x;
        }
    }
}

/*************************************************/

double power7 (double x, long n) {
    if (n == 0) {
        return 1;
    } else {
        if (n % 2 == 0) {
            return power7(x * x, n/2);
        } else {
            return power7(x * x, n/2) * x;
        }
    }
}

/*************************************************/

double aux_power8(double x, long n, double result) {
    if (n == 0) {
        return result;
    } else {
        if (n % 2 == 0) {
            return aux_power8(x * x, n/2, result);
        } else {
            return aux_power8(x * x, n/2, result * x);
        }
    }
}

double power8 (double x, long n) {
    return aux_power8(x, n, 1);
}

/*************************************************/

void aux_power9(double x, long n, double *result) {
    if (n != 0) {
        if (n % 2 == 1) {
            *result = *result * x;
        }
        aux_power9(x * x, n/2, result);
    }
}

double power9 (double x, long n) {
    double result = 1;
    aux_power9(x, n, &result);
    return result;
}


/*************************************************/

//   Observation (1+1/10^k)^(10^k) : calcul immédiat

double power10 (double x, long n)
{
    double r = 1.0 ;
    while (n ISNOT 0)
    { if (n % 2 == 1) then r = r*x ; // no else
        n = n / 2 ;
        x = x * x ;
    }
    return r ;
}

/*************************************************/

double power (double x, long n, int i)
{ switch (i)
    {
        case 1 : return power1(x,n) ; break ;
        case 2 : return power2a(x,n) ; break ;  // 2 pour 2a
        case 0 : return power2b(x,n) ; break ; // 0 pour 2b
        case 3 : return power3(x,n) ; break ;
        case 4 : return power4(x,n) ; break ;
        case 5 : return power5(x,n) ; break ;
        case 6 : return power6(x,n) ; break ;
        case 7 : return power7(x,n) ; break ;
        case 8 : return power8(x,n) ; break ;
        case 9 : return power9(x,n) ; break ;
        case 10 : return power10(x,n) ; break ;
        default : return 0 ;
    }
}

// remarque : les break sony ici inutiles car les returns font déjà des break

/*************************************************/

// memes versions que la 10 mais avec des long double, puis des floats
// but du jeu : observer des variations de precision

// observation :
//   imprécision à partir de k~5 (float), k~12 (double), k~14 (long double)
//   rend 1 à partir de k=8 (float), k=16 (double)
//   rend 1 non observé sur les long double, maxint atteint avant

long double power11 (long double x, long n)
{
    long double r = 1.0 ;
    while (n ISNOT 0)
    { if (n % 2 == 1) then r = r*x ; // no else
        n = n / 2 ;
        x = x * x ;
    }
    return r ;
}

/*************************************************/

float power12 (float x, long n)
{
    float r = 1.0 ;
    while (n ISNOT 0)
    { if (n % 2 == 1) then r = r*x ; // no else
        n = n / 2 ;
        x = x * x ;
    }
    return r ;
}


/*************************************************/
/*                                               */
/*             Ackermann                         */
/*                                               */
/*************************************************/


int A1(int m, int n) {
    if(m==0){
        return n+1;
    }else{
        if(n==0){
            return A1(m-1, 1);
        }else{
            return A1(m-1,(A1(m, n-1)));
        }
    }
}

int Ackermann1 (int m) {
    return A1(m, 0);
}

/*************************************************/

int A2(int m, int n) {
    if(m==0){
        return n+1;
    } else{
        int r=1;
        for(int i=0; i<n+1; i++){
            r= A2(m-1, r);
        }
        return r;
    }
}

int Ackermann2 (int m) {
    return A2(m, 0);
}


/*************************************************/

/* Version itérative en m et recursive en n */

int A3(int m, int n) {
    while (m > 0) {
        if (n == 0) {
            n = 1;
        } else {
            n = A3(m, n - 1);
        }
        m--;
    }
    return n + 1;
}
int Ackermann3 (int m) { return A3(m, 0) ; }

/*************************************************/

//On peut regarder la fonction suivant, version en C de la procedure écrite dans le papier suivant
//J. W. Grossman et RS. Zeitman, An inherently iterative computation of ackermann's function, 1988,
//Theoretical Computer Science
//Volume 57, Issues 2–3, May 1988, Pages 327-330,
//https://www.sciencedirect.com/journal/theoretical-computer-science
//https://www.sciencedirect.com/science/article/pii/0304397588900461
//https://doi.org/10.1016/0304-3975(88)90046-1
//sous licence Elsevier
//On peut remarquer dans le papier des i - current, notamment un i-current = 0, il faut les remplacer par current seul. (spécificité de pascal je pense)
//On peut faire l'hypothèse que c'est la réponse a Ackermann 5.
/**
int A4(int i, int n) {
    int value = 0;
    bool transferring;
    int current;
    int next[20];
    int goal[20];

    // Initialisation des tableaux
    for (current = 0; current <= i; ++current) {
        next[current] = 0;
        goal[current] = 1;
    }
    goal[i]=-1;
    //boucle principal
    do {
        value = next[0] + 1;
        transferring = true;
        current = 0;

        while (transferring) {
            if (next[current] == goal[current]) {
                goal[current] = value;
            } else {
                transferring = false;
            }
            next[current] += 1;
            current += 1;
        }
    } while (next[i] != n + 1);

    return value;
}
*/


int Ackermann4 (int m) { return 0; }

/*************************************************/

int Ackermann5 (int m) { return 0 ; }

/*************************************************/

int Ackermann (int m, int i)
{ switch (i)
    {
        case 1 : return Ackermann1 (m) ; // break ;
        case 2 : return Ackermann2 (m) ; // break ;
        case 3 : return Ackermann3 (m) ; // break ;
        case 4 : return Ackermann4 (m) ; // break ;
        case 5 : return Ackermann5 (m) ; // break ;
        default : return 0 ;
    }
}
/*************************************************/
/*Fonction X */
/*************************************************/

/*iteratif*/
int X_it(int n){
    int x = 2;

    for (int i = 1; i <= n; i++)
    {
        x = x + log2_entier(x);
    }

    return x;
}

/*recursif non-terminal*/
int X_rec(int n){
    int temp;

    if (n==0){
        return 2;
    }else{
        temp = X_rec(n-1);
        return(temp+log2_entier(temp));
    }
}

/*recursif terminal avec sous-fonction*/
int aux_X_rec_ssfct(int n, int x_0){
    int x = x_0;
    if (n<=0){
        return x;
    }else{
        return aux_X_rec_ssfct(n-1, x+log2_entier(x));
    }

}

int X_rec_term_ssfct(int n){   //appel sur log2(x) ?? a verif
    int x = 2;
    return aux_X_rec_ssfct(n, x);
}

/*recursif terminal avec sous-procedure*/
void aux_X_rec_ssproc(int n, int *x_0){
    if (n<=0){
    }else{
        *x_0 = *x_0+log2_entier(*x_0);
        aux_X_rec_ssproc(n-1, x_0);
    }
}

int X_rec_term_ssproc(int n){
    int x = 2;
    aux_X_rec_ssproc(n, &x);
    return x;
}




/*************************************************/
/*                                               */
/*               main                            */
/*                                               */
/*************************************************/


int main(int argc, char** argv)
{

    double x ;
    long double y ;
    float z ;

    long nx ;

    int i,j ;

/******************************************************************************/

    // mettre "if true" vs "if false" selon que vous voulez les tests ou non

/****************  petit test sur le fonctionnement du switch  ************/

    if (true) {

        switch (2)
        {
            case 1 : printf("toc\n") ;  break ;
            case 2 : printf("pata") ;
            case 3 : printf("pouf\n") ;  break ;
            case 4 : printf("youpla") ;
            default : printf("boum\n") ;
        }


        switch (4)
        {
            case 1 : printf("toc\n") ;  break ;
            case 2 : printf("pata") ;
            case 3 : printf("pouf\n") ;  break ;
            case 4 : printf("youpla") ;
            default : printf("boum\n") ;
        }

        printf("\n") ;

    }


/************************  taille des nombres  *************************/

    if (true) {

        printf("ce programme suppose que les long font 8 octets\n") ;
        printf("S'ils n'en font que 4, il faudra utiliser long long\n") ;

        printf("short : %d octets\n", (int) sizeof(short));
        printf("int : %d octets\n", (int) sizeof(int));
        printf("long : %d octets\n", (int) sizeof(long));
        printf("long long : %d octets\n", (int) sizeof(long long));
        printf("float : %d octets\n", (int) sizeof(float));
        printf("double : %d octets\n", (int) sizeof(double));
        printf("long double : %d octets\n", (int) sizeof(long double));
        printf("\n") ;


        printf("ce programme suppose que les doubles font au moins 8 octets\n") ;
        printf("et que ((double) 1+1/10^15) pas 1 \n") ;
        printf("Si ce n'est pas le cas, utiliser des long double \n") ;

        printf("\n") ;
    }

/************************  factorielle  *************************/

    if (true) {

        printf("%ld \n",fact(5)) ;
        printf("%ld \n",fact2(5)) ;
        printf("\n") ;
    }


/******************    Autour de e      *******************************/

    // d'après google,
    // e = 2,7182818284 5904523536 0287471352 6624977572 4709369995
    //       9574966967 6277240766 3035354759 4571382178 5251664274

    if (true) {

        float e1 = Efloat() ;
        double e3 = Edouble() ;
        long double e5 = Elongdouble() ;

        printf(" e1 = %.20f \n", e1) ;
        printf(" e3 = %.30lf \n", e3) ;
        printf(" e3 = %.40Lf \n", e5) ;

    }

    if (true) {
        afficheYfloat() ;
        afficheYdouble() ;
        afficheYlongdouble() ;
    }

/******************    power     *******************************/

    if (true) {

        //   test simplet, vérifie le B.A. BA, test de 2^10 pour toutes les versions

        for(i=0 ; i<=10 ; i++)
            printf("Power %d dit que power(2,10) vaut %.0lf \n", i, power(2,10,i) ) ;

        printf("\n") ;

    }


    if (false) {

        i=5 ;  // numéro de la version que l'on teste

        // test de la résistance de power version i, calcul de (1+1/N)^N
        // pour des N puissances de 10 de plus en plus grosses

        x = 1.0 ;
        nx = 1 ;
        for(j=0 ; j<=15 ; j++)
        {
            printf("power %d ((1+10^-%2d)^(10^%2d)) rend %.12lf\n", i, j, j, power(1+x,nx,i)) ;
            x = x/10 ;
            nx = nx * 10 ;
        }
        printf("\n") ;

    }

    if (true) {

        // tests sur la précision que l'on obtient suivant que
        // l'on utilise float, double, long double

        printf("VERSION 12 avec float \n") ;
        z = 1.0 ;
        nx = 1 ;
        for(j=0 ; j<=18 ; j++)
        {
            printf("power((1+10^-%2d)^(10^%2d)) rend %.12f\n", j, j, power12(1+z,nx)) ;
            z = z/10 ;
            nx = nx * 10 ;
        }
        printf("\n") ;


        printf("VERSION 10 avec double \n") ;
        x = 1.0 ;
        nx = 1 ;
        for(j=0 ; j<=18 ; j++)
        {
            printf("power((1+10^-%2d)^(10^%2d)) rend %.12lf\n", j, j, power10(1+x,nx)) ;
            x = x/10 ;
            nx = nx * 10 ;
        }
        printf("\n") ;


        printf("VERSION 11 avec long double \n") ;
        y = 1.0 ;
        nx = 1 ;
        for(j=0 ; j<=18 ; j++)
        {
            printf("power((1+10^-%2d)^(10^%2d)) rend %.12LF\n", j, j, power11(1+y,nx)) ;
            y = y/10 ;
            nx = nx * 10 ;
        }
        printf("\n") ;



    }

/******************    Ackermann    *******************************/

    if (true) {

        for(i=1 ; i<=5 ; i++)  // numéro de version

            for(j=0 ; j<=4 ; j++)  // test de A(j,0) pour j de 0 à 5

                printf("Ack%d(%d) = %d \n", i, j, Ackermann(j,i)) ;
    }

/***********************************************************************/

/******************    X    *******************************/

    if (true) {
        for(int i=0; i<10; i++){
            printf("X iteratif : %d\n", X_it(i));
        }
        printf("X iteratif : %d\n", X_it(100));
        printf("*******************************************\n");
        for(int i=0; i<10; i++){
            printf("X rec : %d\n", X_rec(i));
        }
        printf("X rec : %d\n", X_rec(100));
        printf("*******************************************\n");
        for(int i=0; i<10; i++){
            printf("X rec terminale avec sous fonction : %d\n", X_rec_term_ssfct(i));
        }
        printf("X rec ss fonction : %d\n", X_rec_term_ssfct(100));
        printf("*******************************************\n");
        for(int i=0; i<10; i++){
            printf("X rec terminale avec sous procedure : %d\n", X_rec_term_ssproc(i));
        }
        printf("X rec ss procedure : %d\n", X_rec_term_ssproc(100));
    }

/***********************************************************************/

    return 0;
}





