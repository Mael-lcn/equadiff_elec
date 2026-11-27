#include <stdio.h>
#include <stdlib.h>

#include "blabla.h"
#include "eq.h"

#define FILENAME_U "resultatU"
#define FILENAME_I "resultatI"


void blabla(int action, float (*calTau)(float, float), float (*evo_tension)(float, float, double, ...), float (*evo_intensite)(float, float, double, ...), float (*time_u)(float, float, double, ...), float (*time_i)(float, float, double, ...))
{
    //resultat: retour des fonctions de calcul
    float resultat, tau, uc, Req, C_Leq, E, ic;

    //choix de l'utilisateur
    int reponse;
    //charge/decharge;  RL/LR
    char *sens = NULL, *type, *name;

    //cas de RC
    if((action == 1) || (action == 2)){
        sens = "charge";
        type = "RC";
        name = "condensateur";
    }
    if(action == 2){
        sens = "decharge";
    }
    //cas de RL
    else if((action == 3) || (action == 4)){
        sens = "charge";
        type = "LR";
        name = "bobine";
    }
    if(action == 4){
        sens = "decharge";
    }
    else if(sens == NULL){
        perror("Erreur critique: le paramètre de la fonction ne correspond pas");
        return;
    }


    printf("Ce programme resoud l'equation differentiel de la %s du %s dans un circuit %s\n\n", sens, name, type);


    printf("Choisiser entre: vos valeurs en tapent: 1 OU test: autre \navec E = 10v tau = 1sec Req = 1hom \n");
    scanf("%d", &reponse);


    //valeur choisie pour les calculs: manuel
    if(reponse == 1)
    {
        printf("Quelle est la tension du generateur ? (en volt !)\n");
        scanf("%f", &E);

        //calcul de la resistance equivalente
        Req = eq(1);

        //meme chose pour capaciter eq
        C_Leq = eq(2);

        //calcul le temps caracteristique
       tau = calTau(Req, C_Leq);

        printf("\nTout cela permet de dire que Tau = %fsec\n\n", tau);
    }
    //valeur test
    else
    {
        E = 10;
        tau = 1;
        Req = 1;
    }

    printf("Que voulez vous calculer,  1: tension et intensiter au cour de t  OU  2: le temps pour atteindre une tension/intensite donnee avec en plus l'avancement de l'autre\n");
    scanf("%d", &reponse);

    //verifie la saisie
    while(reponse != 1 && reponse != 2)
    {
        printf("erreur retaper: 1 ou 2\n");
        scanf("%d", &reponse);
    }

    //evolution au cour de t
    if(reponse == 1)
    {   //pointeur de fichier
        FILE* u, *i;

        //test l'ouverture du fichier
        if(! ((u = fopen(FILENAME_U, "w")) && (i = fopen(FILENAME_I, "w")))){
            perror("critaque erreur: impossible de cree le fichier");
            return; //quitte le programme
        }

        //à tau * 5 on estime que le system est: chargé / dechargé
        for(float t = 0; t < tau * 5; t += (tau / 10)){
            //ecrire les valeurs dans un fichier
            fprintf(u, "%f    %f\n", t, evo_tension(E, tau, t));
            fprintf(i, "%f    %f\n", t, evo_intensite(E, tau, t, Req));
        }

        //ferme les fichiers
        fclose(u);
        fclose(i);

        //ouvre le processus pour tracer le graphe
        FILE *gnuplot = popen("gnuplot -persistent", "w");
        //test l'ouverture
        if(gnuplot == NULL){
            perror("Erreur ouverture de gnuplot");
            return;
        }


        // Tracer le graphique avec GNUplot
        fprintf(gnuplot, "set title \"Évolution de la tension, du courant et de tau dans un circuit RC\"\n");
        fprintf(gnuplot, "set xlabel 'Temps (s)'\n");
        fprintf(gnuplot, "set ylabel 'Tension (V) / Courant (A) / Tau'\n");
        fprintf(gnuplot, "set style line 1 lc rgb 'red' lw 2\n");
        fprintf(gnuplot, "set style line 2 lc rgb 'blue' lw 2\n");
        fprintf(gnuplot, "set style line 3 lc rgb 'green' lw 2\n"); // Ajout du style pour la troisième courbe
        fprintf(gnuplot, "plot '%s' with lines title 'Tension (V)', '%s' with lines title 'Courant (A)'\n", FILENAME_U, FILENAME_I);
        fprintf(gnuplot, "exit\n"); // Quitter GNUplot

        pclose(gnuplot);
    }
    //atteindre une valeur
    else
    {
        printf("\nVous voulez le temps pour 0: ic   1: uc   2: les 2 ?\n\n");
        scanf("%d", &reponse);

        if((reponse == 1) || (reponse == 2))
        {
            printf("Quelle tension doit atteindre uc en volt?\n");
            scanf("%f", &uc);

            //verifie la saisie
            while((uc < 0) || (uc > E)){
                printf("erreur uc doit etre: (uc >= 0) && (uc <= E)\n");
                scanf("%f", &uc);
            }

            //fait le calcul
            resultat = time_u(E, tau, uc);
            printf("Pour une tension de %fv il faut attendre %fsec\n", uc, resultat);

            printf("\nA ce moment: t = %fsec    ic = %fA\n", resultat, evo_intensite(E, tau, Req, resultat));

        }
        if((reponse == 0) || (reponse == 2))
        {
            printf("Quelle intensitee doit atteindre ic en ampere?\n");
            scanf("%f", &ic);

            //verifie la saisie
            while((ic < 0) || (ic > (E / Req))){
                printf("erreur ic doit etre: (uc >= 0) && (uc <= E / Req)\n");
                scanf("%f", &ic);
            }

            resultat = time_i(E, tau, ic, Req);
            printf("\nPour une intensitée de %fA il faut attendre %fsec\n", ic, resultat);

            printf("\nA ce moment: t = %fsec    uc = %fV\n", resultat, evo_tension(E, tau, resultat));

        }
    }
}