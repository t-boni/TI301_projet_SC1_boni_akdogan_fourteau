//
// Created by flasque on 12/10/2026.
//

#ifndef FICHIERS_FOURNIS_CROISSANCE_H
#define FICHIERS_FOURNIS_CROISSANCE_H

#include "alea.h"
#include "arbre.h"

/***
 * @brief tire au hasard si un bourgeon pousse ou non
 * @param float : probabilité de pousse, en % (ex : 95 en pleine lumière)
 * @return 1 si le bourgeon pousse, 0 sinon
 */
int canGrow(float);

/** Tire le nombre de rameaux (1, 2 ou 3) d'un bourgeon qui pousse, avec un seul tirage. */
int howManyBranches(float p1, float p2);

/** Fait naître n rameaux à l'extrémité d'un bourgeon et le transforme en bois. */
void growBud(t_arbre *a, t_rameau *b, int n, int saison);

/** Fait pousser l'arbre pendant un nombre donné de saisons, avec deux files de bourgeons. */
void growTree(t_arbre *a, int nbSaisons);
#endif //FICHIERS_FOURNIS_CROISSANCE_H
