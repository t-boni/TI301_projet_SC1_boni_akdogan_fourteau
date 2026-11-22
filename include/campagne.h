/* campagne.h : partie 3, étape 1 — une campagne de simulations : R forêts, mesures écrites dans deux fichiers CSV (fichier fourni vide, à compléter) */

#ifndef FORET_CAMPAGNE_H
#define FORET_CAMPAGNE_H
#define LONGUEUR_NOM 256
#define CAMPAGNE_HMAX 160
#define CAMPAGNE_PMAX 20000
typedef struct s_campagne {
    int K, E, S;                // nombre d'arbres, écartement, nombre de saisons
    double A;                   // part de lumière retenue par une extrémité de rameau
    int R;                      // nombre de forêts à simuler
    int graine;                 // la forêt numéro r est plantée avec la graine graine + r
    int identique;              // 1 : plantation identique
    char sortie[LONGUEUR_NOM];  // début du nom des deux fichiers de résultats
} t_campagne;

/** Crée une campagne avec les paramètres par défaut. */
t_campagne createCampaign(void);

/** Simule R forêts, puis écrit les résultats dans deux fichiers CSV (par arbre et par forêt). */
int runCampaign(t_campagne c);

#endif //FORET_CAMPAGNE_H
