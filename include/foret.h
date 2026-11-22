/* foret.h : partie 2, étapes 4 à 6 — la forêt, ses grilles d'occupation et de lumière, sa pousse (code fourni, à compléter) */

#ifndef FORET_FORET_H
#define FORET_FORET_H
#include "arbre.h"
#include "arbre_foret.h"

/* ---------------------------------------------------------------- à compléter : la structure t_foret, ici, avant le code fourni */
typedef struct s_foret {
    int K, E, C, HMAX;        // nombre d'arbres, écartement, colonnes (C = K x E), rangées
    double A;                 // part de lumière retenue par une extrémité de rameau
    int P_max;                // nombre maximal de rameaux d'un arbre
    t_arbre_foret *arbres;    // tableau dynamique des K arbres
    int **occupation;         // HMAX x C compteurs d'extrémités de rameaux
    double **lumiere;         // HMAX x C lumières
    int saison;               // nombre de saisons déjà écoulées
} t_foret;
/* ---------------------------------------------------------------- code fourni (ne compile qu'une fois t_foret écrite) */

/***
 * @brief colonne de la case qui contient l'abscisse x (la forêt fait le tour : modulo C)
 * @param f : la forêt
 * @param x : position, éventuellement négative ou au moins égale à C
 * @return la colonne, entre 0 et C - 1
 */
int columnOf(t_foret *f, float x);

/***
 * @brief rangée de la case qui contient l'altitude y (au moins HMAX : dernière rangée)
 * @param f : la forêt
 * @param y : altitude
 * @return la rangée, entre 0 et HMAX - 1
 */
int rowOf(t_foret *f, float y);

/* ---------------------------------------------------------------- à compléter : vos prototypes, à partir d'ici */

/** Crée une forêt de K arbres non plantés, avec ses grilles d'occupation et de lumière. */
t_foret createForest(int K, int E, int HMAX, double A, int P_max);

/** Incrémente l'occupation de la case où se trouve l'extrémité d'un rameau. */
void addToGrid(t_foret *f, t_rameau *r);

/** Ajoute à la grille tous les rameaux d'un sous-arbre (récursif). */
void addTreeToGrid(t_foret *f, t_rameau *r);

/** Calcule la grille de lumière à partir de l'occupation, colonne par colonne de haut en bas. */
void computeLight(t_foret *f);

/** Renvoie la lumière reçue par un rameau (valeur de la case de son extrémité). */
double getLight(t_foret *f, t_rameau *r);

/** Plante les K arbres régulièrement espacés et initialise le générateur aléatoire. */
void plantForest(t_foret *f, int seed, int identique);

/** Fait jouer une saison à un arbre, chaque bourgeon recevant la lumière de sa case. */
void growSeasonInForest(t_foret *f, t_arbre_foret *a);

/** Fait jouer une saison à toute la forêt : calcul des lumières, puis pousse de chaque arbre. */
void growForestSeason(t_foret *f);

/** Fait jouer S saisons à la forêt. */
void simulateForest(t_foret *f, int S);

/** Libère toute la forêt : arbres puis grilles. */
void freeForest(t_foret *f);

#endif //FORET_FORET_H
