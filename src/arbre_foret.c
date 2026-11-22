/* arbre_foret.c : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#include "arbre_foret.h"
#include <stdlib.h>
#include "alea.h"
#include "croissance_step.h"
#include "croissance.h"
float clampDirection(float dir);
#include "croissance_lumiere.h"

int countBranches(t_rameau *r) {
    if (r == NULL) return 0;          // cas de base
    int n = 1;                         // le rameau r lui-même
    for (int j = 0; j < r->nb_fils; j++)
        n += countBranches(r->p_fils[j]); // + rameaux de chaque sous-arbre
    return n;
}

int computeHeight(t_rameau *r) {
    if (r == NULL) return 0;
    int max = r->gen;
    for (int j = 0; j < r->nb_fils; j++) {
        int h = computeHeight(r->p_fils[j]);
        if (h > max) max = h;
    }
    return max;
}

float computeTop(t_rameau *r) {
    float max = r->y;
    for (int j = 0; j < r->nb_fils; j++) {
        float y = computeTop(r->p_fils[j]);
        if (y > max) max = y;
    }
    return max;
}
float computeXMin(t_rameau *r)
{
    float min = r->x;
    for (int j = 0; j < r->nb_fils; ++j) {
        float x = computeXMin(r->p_fils[j]);
        if (x < min) min = x;
    }
    return min;
}

float computeXMax(t_rameau *r)
{
    float max = r->x;
    for (int j = 0; j < r->nb_fils; ++j) {
        float x = computeXMax(r->p_fils[j]);
        if (x > max) max = x;
    }
    return max;
}

int countBuds(t_rameau *r) {
    if (r == NULL) return 0;
    int n;
    if (r->etat == BOURGEON)
        n = 1;
    else
        n = 0;
    for (int j = 0; j < r->nb_fils; j++)
        n += countBuds(r->p_fils[j]);       // + les bourgeons de chaque sous-arbre
    return n;
}

void freeBranches(t_rameau *r) {
    if (r == NULL) return;
    for (int j = 0; j < r->nb_fils; j++)
        freeBranches(r->p_fils[j]);   // 1) libérer les fils
    free(r->p_fils);                  // 2) libérer le tableau des fils
    free(r);                          // 3) libérer le rameau
}

t_arbre_foret createForestTree(int id, float x, float y, int seed)
{
    t_arbre_foret a;
    a.step = createTreeStep(x, y, seed);
    a.id = id;
    a.hauteur = 0;
    a.cime = y;
    a.xmin = x;
    a.xmax = x;
    a.nb_bourgeons = 1;
    a.tronque = 0;
    return a;
}

void freeForestTree(t_arbre_foret *a)
{
    if (a == NULL) return;
    freeBranches(a->step.arbre.pied);
    a->step.arbre.pied = NULL;
    a->step.arbre.nb_rameaux = 0;
    a->nb_bourgeons = 0;
}

void growBudInLight(t_arbre_foret *a, t_rameau *b, int n, double lumiere) {
    b->p_fils = malloc(n * sizeof(t_rameau *));
    for (int i = 0; i < n; i++) {
        float dir, longueur;
        if (i==0) {
            dir =b->dir+randomBetween(-10,10);
        } else {
            int sens = randomInt(2);
            double angle = randomBetween(30,60);
            if (sens == 0) {
                dir =(b->dir -angle);
            }else {
                dir =(b->dir +angle);
            }
        }
        longueur = (0.5 +0.5*lumiere)*randomBetween(0.7,1.3);
        dir = clampDirection(dir);
        t_rameau *r = growBranch(&a->step.arbre,b,a->step.saison,dir, longueur);
        b->p_fils[i] =r ;

        if (r->gen > a->hauteur) a->hauteur = r->gen;
        if (r->y > a->cime) a->cime = r->y;
        if (r->x < a->xmin) a->xmin = r->x;
        if (r->x > a->xmax) a->xmax = r->x;
    }
    b->nb_fils = n ;
    a->nb_bourgeons += n-1;
}

void growSeason(t_arbre_foret *a, double lumiere)
{
    t_queue F = createEmptyQueue();   // file temporaire pour les bourgeons de la saison suivante
    t_rameau *curr;

    // On traite chaque bourgeon de la saison actuelle
    while (!isEmptyQueue(a->step.bourgeons)) {
        curr = dequeue(&a->step.bourgeons);

        if (canGrowInLight(lumiere)) {
            int n = howManyBranchesInLight(lumiere);
            growBudInLight(a, curr, n, lumiere);
            for (int i = 0; i < curr->nb_fils; i++) {
                enqueue(&F, curr->p_fils[i]);           // les nouveaux fils deviennent des bourgeons
            }
        }
        else {
            enqueue(&F, curr);                          // il n'a pas poussé donc il reste un bourgeon
        }
    }

    // On remet tous les bourgeons dans la file de l'arbre :
    while (!isEmptyQueue(F)) {
        enqueue(&a->step.bourgeons, dequeue(&F));
    }

    //On passe à la saison suivante :
    a->step.saison += 1;
}
//test