//
// Created by flasque on 14/10/2026.
//
#include <stdio.h>
#include <stdlib.h>

#include "croissance_step.h"
#include "croissance.h"

// code des fonctions exportées

t_arbre_step createTreeStep(int x,int y,int seed) {
    t_arbre_step a;
    a.arbre = createTree(x,y, seed);
    a.bourgeons = createEmptyQueue();
    a.saison = 0;
    return a;
}

void growTreeStep(t_arbre_step * arbre) {
    t_queue F =createEmptyQueue();
    t_rameau* curr ;
    if (arbre->arbre.pied != NULL) enqueue(&F, arbre -> arbre.pied);
    while (!isEmptyQueue(F)) {
        curr = dequeue(&F);
        if (curr->etat == 0) {
            if (randomReal() <= 0.95) {
                int n = howManyBranches(0.7, 0.25);
                growBud(&arbre->arbre,curr, n, arbre->saison +1);
            }
        }
        for (int i = 0; i < curr->nb_fils; i++) {
            enqueue(&F, curr->p_fils[i]);
        }
    }
    arbre->saison += 1;
}

void clearBuds(t_arbre_step *arbre) {
    while (!isEmptyQueue(arbre->bourgeons)) {
        dequeue(&arbre->bourgeons);
    }
}