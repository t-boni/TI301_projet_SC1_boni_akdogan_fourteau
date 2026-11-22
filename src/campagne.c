/* campagne.c : partie 3, étape 1 — une campagne de simulations : R forêts, mesures écrites dans deux fichiers CSV (fichier fourni vide, à compléter) */

#include "campagne.h"

t_campagne createCampaign(void) {
    t_campagne a;
    a.K = 50;
    a.E = 3;
    a.A = 0.25;
    a.S = 120;
    a.R = 1;
    a.graine = 1;
    a.sortie[100] ="output/campagne";
    return a;
}
#include "campagne.h"
#include "foret.h"
#include "arbre_foret.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

t_campagne createCampaign(void)
{
    t_campagne c;
    c.K = 50;
    c.E = 3;
    c.A = 0.25;
    c.S = 120;
    c.R = 1;
    c.graine = 1;
    c.identique = 0;
    strcpy(c.sortie, "output/campagne");
    return c;
}

int runCampaign(t_campagne c)
{
    char nom_arbres[LONGUEUR_NOM + 32];
    char nom_forets[LONGUEUR_NOM + 32];
    sprintf(nom_arbres, "%s_arbres.csv", c.sortie);
    sprintf(nom_forets, "%s_forets.csv", c.sortie);

    FILE *f_arbres = fopen(nom_arbres, "w");
    if (f_arbres == NULL)
    {
        printf("Erreur : impossible de creer %s\n", nom_arbres);
        return 0;
    }

    FILE *f_forets = fopen(nom_forets, "w");
    if (f_forets == NULL)
    {
        printf("Erreur : impossible de creer %s\n", nom_forets);
        fclose(f_arbres);
        return 0;
    }

    // Lignes de commentaire et d'en-tête
    fprintf(f_arbres, "# K=%d E=%d A=%.3f S=%d R=%d graine=%d identique=%d HMAX=%d P_max=%d\n",
            c.K, c.E, c.A, c.S, c.R, c.graine, c.identique, CAMPAGNE_HMAX, CAMPAGNE_PMAX);
    fprintf(f_arbres, "foret;arbre;rameaux;hauteur;cime;extension;tronque\n");

    fprintf(f_forets, "# K=%d E=%d A=%.3f S=%d R=%d graine=%d identique=%d HMAX=%d P_max=%d\n",
            c.K, c.E, c.A, c.S, c.R, c.graine, c.identique, CAMPAGNE_HMAX, CAMPAGNE_PMAX);
    fprintf(f_forets, "foret;rameaux;cime_moy;extension_moy\n");

    clock_t debut = clock();

    for (int r = 0; r < c.R; r++)
    {
        t_foret f = createForest(c.K, c.E, c.A, CAMPAGNE_HMAX, CAMPAGNE_PMAX);
        plantForest(&f, c.graine + r, c.identique);
        simulateForest(&f, c.S);

        int total_rameaux = 0;
        double somme_cime = 0.0;
        double somme_ext = 0.0;

        for (int i = 0; i < c.K; i++)
        {
            t_arbre_foret *a = &f.arbres[i];
            int nb_r = countBranches(a->step.arbre.pied);
            double ext = a->xmax - a->xmin;

            fprintf(f_arbres, "%d;%d;%d;%d;%.3f;%.3f;%d\n",
                    r, i, nb_r, a->hauteur, a->cime, ext, a->tronque);

            total_rameaux += nb_r;
            somme_cime += a->cime;
            somme_ext += ext;
        }

        fprintf(f_forets, "%d;%d;%.4f;%.4f\n",
                r, total_rameaux, somme_cime / c.K, somme_ext / c.K);

        printf("Foret %d/%d (graine %d) : %d rameaux\n", r + 1, c.R, c.graine + r, total_rameaux);

        freeForest(&f);
    }

    fclose(f_arbres);
    fclose(f_forets);

    double duree = (double)(clock() - debut) / CLOCKS_PER_SEC;
    printf("Campagne terminee en %.3f s\n", duree);

    return 1;
}
