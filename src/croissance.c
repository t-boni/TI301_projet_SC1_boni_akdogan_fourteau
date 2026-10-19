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

int howManyBranches(float p1, float p2)
{
    float u = randomReal();

    if (u < p1){
        return 1;
    }
    if (u < p1 + p2){
        return 2;
    }
    return 3;
}

void growBud(t_arbre *a, t_rameau *b, int n, int saison) {
    b->etat = BOIS;
    t_rameau ** fils = malloc(n*sizeof(t_rameau *));
    fils[0] = growBranch(a, b, saison, clampDirection(b->dir + randomBetween(-10,10)), randomBetween(0.7, 1.3));
    for (int i = 1; i < n; i++) {
        if (randomInt(2)) {
            fils[i] = growBranch(a, b, saison, clampDirection(b->dir + randomBetween(30,60)), randomBetween(0.7,1.3));
        }
        else {
            fils[i] = growBranch(a, b, saison, clampDirection(b->dir - randomBetween(30,60)), randomBetween(0.7,1.3));
        }
    }
    b->p_fils = fils;
    b->nb_fils = n;
    }

void growTree(t_arbre *a, int nbSaisons) {
    t_queue F =createEmptyQueue();
    t_queue G = createEmptyQueue();
    enqueue(&F, a->pied);
    for (int i = 0; i < nbSaisons; i++) {
        while (!isEmptyQueue(F)) {
            t_rameau *d = dequeue(&F);
            if (randomReal() <= 0.95) {
                int n = howManyBranches(0.7, 0.25);
                growBud(a,d, n, nbSaisons);
                for (int j = 0; j < n; j++) {
                    enqueue(&G, d->p_fils[j]);
                }
            }else {
                enqueue(&G, d);
            }
        }
        while (!isEmptyQueue(G)) {
            enqueue(&F, dequeue(&G));
        }
    }
}