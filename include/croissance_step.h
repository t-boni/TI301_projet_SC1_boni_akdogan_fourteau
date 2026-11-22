//
// Created by flasque on 14/10/2026.
//

#ifndef FICHIERS_FOURNIS_CROISSANCE_STEP_H
#define FICHIERS_FOURNIS_CROISSANCE_STEP_H

#include "arbre.h"
#include "queue.h"

typedef struct s_arbre_step {
    t_arbre arbre;        // l'arbre lui-même (pied, nombre de rameaux, graine)
    t_queue bourgeons;    // bourgeons qui peuvent pousser à la prochaine saison
    int saison;           // nombre de saisons déjà écoulées
} t_arbre_step;

/** Crée un arbre prêt à pousser saison par saison. */
t_arbre_step createTreeStep(float x, float y, int seed);

/** Fait pousser l'arbre pendant une seule saison. */
void growTreeStep(t_arbre_step * arbre);

/** Vide la file des bourgeons : l'arbre ne pousse plus ensuite. */
void clearBuds(t_arbre_step * arbre);

#endif //FICHIERS_FOURNIS_CROISSANCE_STEP_H
