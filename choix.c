#include <stdio.h>

#include "choix.h"
#include "blabla.h"
#include "equadiff.h"


void intervalle(int c)
{
    while (c < 1 || c > 2)
    {
        printf("erreur: taper 1 ou 2 seulement\n");
        scanf("%d", &c);
    }
}


void choix()
{
    // resultat du choix: 1) charge/decharge;   2) rc/rl
    int c1, c2, refaire = 0;

    while(! refaire){
        //choisi ce qu'on fait
        printf("taper 1 pour la charge, 2 pour la decharge\n");
        scanf("%d", &c1);
        intervalle(c1);  //verifie la valeur

        //choisi sur quoi on le fait
        printf("taper 1 pour rc, 2 pour rl \n");
        scanf("%d", &c2);
        intervalle(c2);

        //charge
        if(c1 == 1){
            //RC
            if(c2 == 1)
                blabla(1, tau_rc, charge_uc_de_t, charge_ic_de_t_OU_decharge_ul_de_t, equaRC_charge, equaRC_charge_ic_ou_il_decharge);
            //LR
            else
                blabla(3, tau_lr, charge_ul_de_t_OU_decharge_uc_de_t,charge_il_de_t, equaRL_charge_ul_OU_uc_decharge, equaRC_charge);
        }
        //decharge
        else{
            //RC
            if(c2 == 1)
                blabla(2, tau_rc, charge_ul_de_t_OU_decharge_uc_de_t, decharge_ic_de_t, equaRL_charge_ul_OU_uc_decharge, equaRC_charge_ic_ou_il_decharge);
            //LR
            else
                blabla(4, tau_lr, decharge_ul_de_t, charge_ic_de_t_OU_decharge_ul_de_t, equaRC_charge, equaRC_charge_ic_ou_il_decharge);
        }
        printf("\n");
        //marque la fin du prog
        for(int i = 0; i < 100; i++){
            printf("-");
        }
        //decide de refaire ou non
        printf("\nPour refaire un autre calcul faites 0 et pour quitter n'importe\n");
        scanf("%d", &refaire);
        printf("\n\n\n");
    }
}