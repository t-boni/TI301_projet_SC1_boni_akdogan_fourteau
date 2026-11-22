/* campagne.c : partie 3, étape 1 — une campagne de simulations : R forêts, mesures écrites dans deux fichiers CSV (fichier fourni vide, à compléter) */

#include "campagne.h"

t_campagne createCampaign(void) {
    t_campagne a;
    a.K = 50;
    a.E = 3;
    a.A = 0.25;
    a.S = 120;
    a.R = 1;
    a.graine = 1;
    a.sortie[100] ="output/campagne";
    return a;
}
