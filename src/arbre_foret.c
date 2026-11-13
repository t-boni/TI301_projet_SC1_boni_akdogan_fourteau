/* arbre_foret.c : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#include "arbre_foret.h"

#include "queue.h"

int countBranches(t_rameau *r) {
    t_queue d = createEmptyQueue();
    t_rameau * curr;
    if (r!=NULL) enqueue(&d, r);
    int i = 1;
    while (!isEmptyQueue(d)) {
        curr = dequeue(&d);
        for (int j = 0; j < curr->nb_fils; j++) {
            enqueue(&d, curr->nb_fils[j]);
            i ++;
        }
    }
    return i;
}

int computeHeight(t_rameau *r) {
    t_queue d = createEmptyQueue();
    t_rameau * curr;
    if (r!=NULL) enqueue(&d, r);
    int i = r->gen;
    while (!isEmptyQueue(d)) {
        curr = dequeue(&d);
        for (int j = 0; j <curr->nb_fils; j++) {
            enqueue(&d, curr->nb_fils[j]);
        }
        if (curr->gen > i) i = curr->gen;
        return i;
    }
}

int computeTop(t_rameau *r) {

    return 0;
}