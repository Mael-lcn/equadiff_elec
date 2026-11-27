#include <stdio.h>
#include <math.h>
#include <stdarg.h>

#include "equadiff.h"


//TAU   temps caracteristique
//pour rc
float tau_rc(float Req, float Ceq){
    return (Req * Ceq);
}

//pour rl
float tau_lr(float Req, float Leq){
    return (Leq / Req);
}



//recuper le dernier 1er arg de va_arg
float getArg(va_list args){

    float Req = va_arg(args, double); // Extraction de Req de la liste d'arguments
    va_end(args);
    return Req;
}



//EQUA DIFF

//charge: temps qu'il faut pour atteindre un uc donner
float equaRC_charge(float E, float tau, double uc, ...)
{
    /*
    printf("on commence par la loi des mailles\n");
    printf("on a donc E = ur_eq - uc\n");
    printf("E = Req*i +uc\n");
    printf("ca nous donne (duc/dt) + (uc*1/taux)<-k1 = (E/taux)<-k2\n");
    printf(" pour resoudre l'equation on la mets sous la forme : uc(t)= Ae^(-t/taux)\n");
    printf(" solution part: uc = k2/k1 (=B) \n  donc uc = E\n");
    printf("Quand t->0 uc(t)=0 car pas charger du tout et A*e =1 donc il reste A+B=0 A=-E");
    printf("on vas donc donner le temps pour atteindre la tension voulue avec  t = log((E - uc) / E) * (-tau);\n");
    printf("place au calcule\n\n");
    */

    return (log((E - uc) / E) * (-tau));  // donne un temps
}


//charge: uc au cours du temps
float charge_uc_de_t(float E, float tau, double t, ...)
{
    /*
    printf("on commence par la loi des mailles\n");
    printf("on a donc E= ur_eq-uc \n ");
    printf("E= Req*i +uc   \n ");
    printf("ca nous donne (duc/dt) + (uc*1/tau)<-k1 = (E/tau)<-k2  \n ");
    printf(" pour resoudre l'equation on la mets sous la forme : uc(t)= Ae^(-t/tau) \n");
    printf(" solution part: uc = k2/k1 (=B) \n  donc uc = E \n ");
    printf("Quand t->0 uc(t)=0 car pas charger du tout et A*e = 1 donc il reste A+B=0 A=-E \n ");
    printf("on vas donc donner uc au cour du temps avec  uc = E * (1 - exp ^ (-t / tau)) \n");
    printf("place au calcule \n ");
    */

    return (E * (1 - exp(-t / tau)));
}


//charge: temps qu'il faut pour atteindre un ic donner  decharge: temps qu'il faut pour atteindre un il donner
float equaRC_charge_ic_ou_il_decharge(float E, float tau, double ic, ...)
{   /*
    printf("on vas donc donner le temps pour atteindre l'intensitee voulue avec  t = log((ic * Req) / E) * (-tau) \n");
    printf("place au calcule \n ");
    */

    va_list args;
    va_start(args, ic); // Commencer la liste d'arguments variables

    float Req = getArg(args); // Extraction de Req de la liste d'arguments

    return (log((ic * Req) / E) * (-tau));
}


//charge: ic au cours du temps   decharge: il au cours de t
float charge_ic_de_t_OU_decharge_ul_de_t(float E, float tau, double t, ...)
{
    /*
    printf("on vas donc donner uc au cour du temps avec  ic = (E / Req) * exp(-t / tau) \n");
    printf("place au calcule\n");
    */

    va_list args;
    va_start(args, t); // Commencer la liste d'arguments variables

    float Req = getArg(args); // Extraction de Req de la liste d'arguments

    return ((E / Req) * exp(-t / tau));
}


//charge: il au cour du temp
float charge_il_de_t(float E, float tau, double t, ...)
{
    /*
    printf("on commence par la loi des mailles \n ");
    printf("on a donc E= ur_eq-uc \n ");
    printf("E= Req*i +uc   \n ");
    printf("ca nous donne (duc/dt) + (uc*1/tau)<-k1 = (E/tau)<-k2  \n ");
    printf(" pour resoudre l'equation on la mets sous la forme : uc(t)= Ae^(-t/tau) \n");
    printf(" solution part: uc = k2/k1 (=B) \n  donc uc = E \n ");
    printf("Quand t->0 uc(t)=0 car pas charger du tout et A*e =1 donc il reste A+B=0 A=-E \n ");
    printf("on vas donc donner ic au cour du temps avec  ic = (E/Req) * (1 - exp ^ (-t / tau)) \n");
    printf("place au calcule \n ");
    */

    va_list args;
    va_start(args, t); // Commencer la liste d'arguments variables

    float Req = getArg(args); // Extraction de Req de la liste d'arguments

    return ((E / Req) * (1 - exp(-t / tau)));
}


//charge: ul au cour de t   decharge: uc au cour de t
float charge_ul_de_t_OU_decharge_uc_de_t(float E, float tau, double t, ...)
{
    return (E * (exp(-t / tau)));
}


//charge: temps qu'il faut pour atteindre un ul donner    decharge: temps qu'il faut pour atteindre un uc donner
float equaRL_charge_ul_OU_uc_decharge(float E, float tau, double ul, ...)
{
    /*
    printf("on commence par la loi des mailles \n ");
    printf("on a donc E= ur_eq-uc \n ");
    printf("E= Req*i +uc   \n ");
    printf("ca nous donne (duc/dt) + (uc*1/taux)<-k1 = (E/taux)<-k2  \n ");
    printf(" pour resoudre l'equation on la mets sous la forme : uc(t)= Ae^(-t/taux) \n");
    printf(" solution part: uc = k2/k1 (=B) \n  donc uc = E \n ");
    printf("Quand t->0 uc(t)=0 car pas charger du tout et A*e =1 donc il reste A+B=0 A=-E");
    printf("on vas donc donner le temps pour atteindre la tension voulue avec  t = log((E - uc) / E) * (-tau); \n ");
    printf("place au calcule \n ");
    */
    return (log(ul / E) * (-tau)); // donne un temps
}


//decharge: ic au cours du temps
float decharge_ic_de_t(float E, float tau, double t, ...)
{
    va_list args;
    va_start(args, t); // Commencer la liste d'arguments variables

    float Req = getArg(args); // Extraction de Req de la liste d'arguments

    return (-(E / Req) * exp(-t / tau));
}


//decharge: ul au cours du temps
float decharge_ul_de_t(float E, float tau, double t, ...)
{
    va_list args;
    va_start(args, t); // Commencer la liste d'arguments variables

    float Req = getArg(args); // Extraction de Req de la liste d'arguments

    return (-E * exp(-t / tau));
}