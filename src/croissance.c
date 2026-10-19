//
// Created by flasque on 12/10/2026.
//
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "croissance.h"
#include "queue.h"

// prototypes des fonctions locales

float clampDirection(float);

// code des fonctions locales

float clampDirection(float dir)
{
    float res = dir;

    if (res < -80)
    {
        res = -80;
    }
    else if (res > 80)
    {
        res = 80;
    }

    return res;
}

// code des fonctions exportées

int canGrow(float probabilite)
{
    return (randomReal() < probabilite / 100.0);
}

int howManyBranches(float p1, float p2) {
    return 0;
}

void growBud(t_arbre *a, t_rameau *b, int n, int saison) {

}

void growTree(t_arbre *a, int nbSaisons) {
t_queue F =createEmptyQueue();
t_queue G = createEmptyQueue();
    enqueue(&F, a->pied);
    for (int i = 0; i < nbSaisons; i++) {
        while (!isEmptyQueue(F)) {
            if (randomReal() <= 0.95) {

            }



        }
    }
}