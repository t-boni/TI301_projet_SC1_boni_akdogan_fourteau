//
// Created by flasque on 14/10/2026.
//
#include <stdio.h>
#include <stdlib.h>

#include "croissance_step.h"
#include "croissance.h"

// code des fonctions exportées

t_arbre_step createTreeStep() {
    t_arbre_step a;
    a.arbre = createTree(0,0, 0);
    a.bourgeons = createEmptyQueue();
    a.saison = 0;
    return a;
}

void growTreeStep(t_arbre_step * arbre){
    arbre->saison += 1;
    growTree(&arbre->arbre, arbre->saison);
}

void clearBuds(t_arbre_step *arbre) {
    while (!isEmptyQueue(arbre->bourgeons)) {
        dequeue(&arbre->bourgeons);
    }
}