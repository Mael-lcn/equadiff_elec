#include <stdio.h>

#include "eq.h"


float eq(int objet)
{   
    //eq: valeur eq d'un pack;    c: valeur courante  res: equivalence final
    float eq, c, res = 0;
    //ns: nb en serie;  np: nb en //
    int ns, np;
    //name: abreviation;    unit: unite;    str: nom du l'objet
    char* name, *unit, *str;

    //ajuste les noms
    if(objet == 1){
        str = "resistance";
        name = "R";
        unit = "homs";
    }
    else if(objet == 2){
        str = "condensateur";
        name = "C";
        unit = "farad";
    }
    else{
        str = "condensateur";
        name = "bobine";
        unit = "henry";
    }

    printf("\nNous allons calculer la %s equivalente !\n", str);
    printf("Combien de %s %s avez vous en série ? ( = pack)\n", str, name);
    scanf("%d", &ns);

    //verifie la saisie
    while(ns < 1){
        printf("erreur: Combien de %s %s avez vous en série ? Il en faut au moins 1\n", str, name);
        scanf("%d", &ns);
    }

    //si on a la meme regle de calcul que pour celle des resistance (bobine par example)
    if((objet == 1) || (objet == 3)){
        //calcul la valeur equivalente
        for(int i = 1; i <= ns; i++)
        {
            printf("Donnez la valeur de cette 1er %s du pack %d\n", str, i);
            scanf("%f", &eq);

            printf("Combien de %s sont en derivation à cette %d %s ?\n", str, i, str);
            scanf("%d", &np);

            for(int j = 0; j < np; j++)
            {
                printf("Donner la valeur de la %s %d en %s:\n", str, j+2, unit);
                scanf("%f", &c);

                eq = (c * eq) / (c + eq);
            }
            //mets a jour le resultat
            res += eq; 

            printf("Apres le calcul du pack %d on à: %seq = %f %s\n\n", i, name, eq, unit);
        }
    }
    //si on a l'autre regle de calcul
    else{
        for(int i = 1; i <= ns; i++)
        {
            printf("Donnez la valeur de ce 1er %s du pack %d\n", str, i);
            scanf("%f", &eq);

            printf("Combien de %s sont en derivation à ce %d %s ?\n",str, i, str);
            scanf("%d", &np);

            for(int j = 0; j < np; j++)
            {
                printf("Donner la valeur de la %s %d en %s:\n", str, j+2, unit);
                scanf("%f", &c);

                eq += c;
            }
            //intialise res
            if(i == 1)
                res = eq;
            else
                res = (res * eq) / (res + eq);

            printf("Apres le calcul du pack %d on à: %seq = %f %s\n\n", i, name, eq, unit);
        }
    }

    printf("La %seq du circuit vaut %f %s\n\n", name, res, unit);

    return res;
}