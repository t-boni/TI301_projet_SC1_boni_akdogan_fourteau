/* foret.c : partie 2, étapes 4 à 6 — la forêt, ses grilles d'occupation et de lumière, sa pousse (code fourni, à compléter) */

#include <math.h>
#include "foret.h"
#include <stdlib.h>
#include "alea.h"
#include "croissance_lumiere.h"
#include "croissance.h"

/* ---------------------------------------------------------------- code fourni */

int columnOf(t_foret *f, float x)
{
    // en C, -1 % 12 vaut -1 : on ramène le reste entre 0 et C - 1
    int c = (int) floorf(x) % f->C;

    if (c < 0)
    {
        c += f->C;
    }

    return c;
}

int rowOf(t_foret *f, float y)
{
    int r = (int) floorf(y);

    if (r >= f->HMAX)
    {
        r = f->HMAX - 1;
    }
    else if (r < 0)
    {
        r = 0;      // ne se produit pas (un fils est toujours plus haut que son parent) : simple précaution
    }

    return r;
}

/* ---------------------------------------------------------------- à compléter : vos fonctions, à partir d'ici */
t_foret createForest(int K, int E, int HMAX, double A, int P_max)
{
    t_foret f;
    f.K = K;
    f.E = E;
    f.C = K * E;
    f.HMAX = HMAX;
    f.A = A;
    f.P_max = P_max;
    f.saison = 0;

    f.arbres = malloc(K * sizeof(t_arbre_foret));
    f.occupation = malloc(HMAX * sizeof(int *));
    f.lumiere = malloc(HMAX * sizeof(double *));

    for (int i = 0; i < HMAX; i++)
    {
        f.occupation[i] = calloc(f.C, sizeof(int));
        f.lumiere[i] = calloc(f.C, sizeof(double));
    }

    return f;
}
void addToGrid(t_foret *f, t_rameau *r)
{
    int row = rowOf(f, r->y);
    int col = columnOf(f, r->x);
    f->occupation[row][col]++;
}void addTreeToGrid(t_foret *f, t_rameau *r)
{
    if (r != NULL)
    {
        addToGrid(f, r);

        for (int i = 0; i < r->nb_fils; i++)
        {
            addTreeToGrid(f, r->p_fils[i]);
        }
    }
}void computeLight(t_foret *f)
{
    double facteur = 1.0 - f->A;
    for (int col = 0; col < f->C; col++)
    {
        double lum = 1.0;
        for (int row = f->HMAX - 1; row >= 0; row--)
        {
            f->lumiere[row][col] = lum;
            for (int k = 0; k < f->occupation[row][col]; k++)
            {
                lum *= facteur;
            }
        }
    }
}
double getLight(t_foret *f, t_rameau *r)
{
    int row = rowOf(f, r->y);
    int col = columnOf(f, r->x);

    return f->lumiere[row][col];
}

void plantForest(t_foret *f, int seed, int identique)
{
    for (int i = 0; i < f->K; i++) {
        float x = i * f->E + f->E / 2.0f;
        f->arbres[i] = createForestTree(i, x, 1, seed);
    }
    randomInit(seed);

    if (identique == 0) {
        for (int i = 0; i < f->K; i++) {
            double alt = randomBetween(0.5, 1.5);
            t_rameau *pied = f->arbres[i].step.arbre.pied;
            pied->y = alt;
            pied->longueur = alt;
            f->arbres[i].cime = alt;
        }
    }
    for (int i = 0; i < f->K; i++) {
        addToGrid(f, f->arbres[i].step.arbre.pied);
    }


}
void growSeasonInForest(t_foret *f, t_arbre_foret *a)
{
    if (a->tronque)
    {
        a->step.saison += 1;
        return;
    }

    t_queue F = createEmptyQueue();
    t_rameau *curr;

    while (!isEmptyQueue(a->step.bourgeons))
    {
        curr = dequeue(&a->step.bourgeons);
        double L = getLight(f, curr);

        if (canGrowInLight(L))
        {
            int n = howManyBranchesInLight(L);
            growBudInLight(a, curr, n, L);

            for (int i = 0; i < curr->nb_fils; i++)
            {
                t_rameau *fils = curr->p_fils[i];
                enqueue(&F, fils);
                addToGrid(f, fils);
            }
        }
        else
        {
            enqueue(&F, curr);
        }
    }

    // 3. On remet les bourgeons pour la saison suivante
    while (!isEmptyQueue(F))
    {
        enqueue(&a->step.bourgeons, dequeue(&F));
    }

    // 4. On passe à la saison suivante
    a->step.saison += 1;

    // 5. Si l'arbre a au moins P_max rameaux, on le marque tronqué
    if (countBranches(a->step.arbre.pied) >= f->P_max)
    {
        a->tronque = 1;
    }
}
void growForestSeason(t_foret *f)
{
    computeLight(f);
    for (int i = 0; i < f->K; i++)
    {
        growSeasonInForest(f, &f->arbres[i]);
    }
}

void simulateForest(t_foret *f, int S)
{
    for (int s = 0; s < S; s++)
    {
        growForestSeason(f);
    }
}

void freeForest(t_foret *f)
{
    for (int i = 0; i < f->K; i++)
    {
        clearBuds(&f->arbres[i].step);
        freeBranches(f->arbres[i].step.arbre.pied);
    }
    free(f->arbres);
    for (int row = 0; row < f->HMAX; row++)
    {
        free(f->occupation[row]);
        free(f->lumiere[row]);
    }
    free(f->occupation);
    free(f->lumiere);
}

