#include <stdio.h>
#include <stdlib.h>
#include "arbre.h"
#include "arbres_utils.h"
#include "dessin.h"
#include "alea.h"
#include "queue.h"
#include "croissance.h"
#include "croissance_step.h"
#include "sauver_arbre.h"
#include "arbre_foret.h"
#include "croissance_lumiere.h"
#include "foret.h"
#include "sauver_foret.h"
#include "statistiques.h"
#include "campagne.h"
void ex18() {
    t_campagne t = createCampaign();
    t.K = 500;
    t.S = 60;
    t.R = 100;
    runCampaign(t);
}
int main(void) {
    ex18();
    return 0;
}