/* arbre_foret.h : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#ifndef FORET_ARBRE_FORET_H
#define FORET_ARBRE_FORET_H
#include "croissance_step.h"
#include "arbre.h"

typedef struct s_arbre_foret {
    t_arbre_step step;    // l'arbre, sa file de bourgeons et sa saison (partie 1, étape 3)
    int id;               // numéro de l'arbre dans la forêt
    int hauteur;          // génération maximale de ses rameaux
    float cime;           // altitude maximale des extrémités de ses rameaux
    float xmin, xmax;     // positions x minimale et maximale des extrémités de ses rameaux
    int nb_bourgeons;     // nombre de bourgeons (le nombre d'éléments de la file)
    int tronque;          // 1 si l'arbre a atteint P_max rameaux : il ne pousse plus
} t_arbre_foret;

/** Compte les rameaux d'un sous-arbre (récursif). */
int countBranches(t_rameau *r);

/** Calcule la hauteur du sous-arbre, c'est-à-dire la génération maximale (récursif). */
int computeHeight(t_rameau *r);

/** Calcule l'altitude maximale d'une extrémité du sous-arbre (récursif). */
float computeTop(t_rameau *r);

/** Calcule la plus petite position horizontale d'une extrémité (récursif). */
float computeXMin(t_rameau *r);

/** Calcule la plus grande position horizontale d'une extrémité (récursif). */
float computeXMax(t_rameau *r);

/** Compte les bourgeons (feuilles) du sous-arbre. */
int countBuds(t_rameau *r);

/** Libère tous les rameaux d'un sous-arbre et leurs tableaux de fils (récursif). */
void freeBranches(t_rameau *r);

/** Fait naître n rameaux à un bourgeon selon la lumière et met à jour les mesures de l'arbre. */
void growBudInLight(t_arbre_foret *a, t_rameau *b, int n, double lumiere);

/** Fait jouer une saison à l'arbre avec la même lumière pour tous ses bourgeons. */
void growSeason(t_arbre_foret *a, double lumiere);

/** Libère un arbre de forêt : la file des bourgeons, puis tous les rameaux. */
void freeForestTree(t_arbre_foret *a);

/** Crée un arbre de forêt réduit à son pied, avec ses mesures initialisées. */
t_arbre_foret createForestTree(int id, float x, float y, int seed);

#endif //FORET_ARBRE_FORET_H

//test
