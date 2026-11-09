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
/*
void growBud(t_arbre *a, t_rameau *b, int n, int saison) {
    b->etat = BOIS;
    t_rameau ** fils = malloc(n*sizeof(t_rameau *));
    fils[0] = growBranch(a, b, saison, clampDirection(b->dir + randomBetween(-10,10)), randomBetween(0.7, 1.3));
    for (int i = 1; i < n; i++) {
        if (randomInt(2)==0) {
            fils[i] = growBranch(a, b, saison, clampDirection(b->dir + randomBetween(30,60)), randomBetween(0.7,1.3));
        }
        else {
            fils[i] = growBranch(a, b, saison, clampDirection(b->dir - randomBetween(30,60)), randomBetween(0.7,1.3));
        }
    }
    b->p_fils = fils;
    b->nb_fils = n;
    }
*/
void growBud(t_arbre *p_a, t_rameau *p_bourgeon, int n, int saison)
{
    double dir;
    float longueur;

    assert(p_bourgeon->etat == BOURGEON);

    p_bourgeon->p_fils = (t_rameau **) malloc(n * sizeof(t_rameau *));
    if (p_bourgeon->p_fils == NULL)
    {
        printf("CRITICAL ERROR : cannot allocate sons array\n");
        exit(-1);
    }

    for (int cpt = 0; cpt < n; cpt++)
    {
        if (cpt == 0)
        {
            // le premier rameau prolonge son parent
            dir = p_bourgeon->dir + randomBetween(-10, 10);
        }
        else
        {
            // les autres partent à gauche (0) ou à droite (1)
            if (randomInt(2) == 0)
            {
                dir = p_bourgeon->dir - randomBetween(30, 60);
            }
            else
            {
                dir = p_bourgeon->dir + randomBetween(30, 60);
            }
        }
        longueur = (float) randomBetween(0.7, 1.3);
        p_bourgeon->p_fils[cpt] = growBranch(p_a, p_bourgeon, saison, clampDirection((float) dir), longueur);
    }
    p_bourgeon->nb_fils = n;

    return;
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
                growBud(a,d, n, i+1);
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